#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// 30XX - No Health Damage 1.0.0, x64
// Match the percentage calculation and both branch targets. Mask RIP offsets.
static const unsigned char pattern[] = {
    0x48, 0xbb, 0x0b, 0xd7, 0xa3, 0x70, 0x3d, 0x0a, 0xd7, 0xa3, 0x48, 0x85, 0xff, 0x7e, 0x38, 0x8b,
    0x0d, 0,    0,    0,    0,    0x83, 0xf9, 0x64, 0x74, 0x2a, 0x8b, 0x05, 0,    0,    0,    0,
    0x83, 0xc0, 0xfa, 0x83, 0xf8, 0x05, 0x76, 0x1c, 0x48, 0x0f, 0xaf, 0xcf, 0x48, 0x8b, 0xc3, 0x48,
    0xf7, 0xe9, 0x48, 0x8d, 0x3c, 0x11, 0x48, 0xc1, 0xff, 0x06, 0x48, 0x8b, 0xc7, 0x48, 0xc1, 0xe8,
    0x3f, 0x48, 0x03, 0xf8, 0x48, 0x85, 0xff, 0x75, 0x38, 0x45, 0x89, 0xbe, 0x94, 0x02, 0,    0};
static BYTE *find_site(BYTE *code, DWORD size) {
    BYTE *found = nullptr;
    for (SIZE_T i = 0; i + sizeof(pattern) <= size; i++) {
        if (code[i] != pattern[0])
            continue;
        unsigned j = 1;
        for (; j < sizeof(pattern); j++) {
            if ((j >= 17 && j < 21) || (j >= 28 && j < 32))
                continue;
            if (code[i + j] != pattern[j])
                break;
        }
        if (j == sizeof(pattern)) {
            if (found)
                return nullptr;
            found = code + i + 15;
        }
    }
    return found;
}
static const char *apply_health(BYTE *base) {
    IMAGE_NT_HEADERS64 *nt =
        reinterpret_cast<IMAGE_NT_HEADERS64 *>(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt);
    for (unsigned k = 0; k < nt->FileHeader.NumberOfSections; k++, s++) {
        if (!(s->Characteristics & IMAGE_SCN_MEM_EXECUTE) || s->Name[0] != '.' ||
            s->Name[1] != 't' || s->Name[2] != 'e' || s->Name[3] != 'x' || s->Name[4] != 't' ||
            s->Name[5])
            continue;
        BYTE *p = find_site(base + s->VirtualAddress, s->Misc.VirtualSize);
        if (!p)
            return "Skipped: expected one damage pattern match.";
        // Positive damage only. xor edi,edi / jmp to original test rdi,rdi / nop x2.
        const BYTE patch[] = {0x31, 0xff, 0xeb, 0x31, 0x90, 0x90};
        DWORD old, tmp;
        if (!VirtualProtect(p, sizeof patch, PAGE_EXECUTE_READWRITE, &old))
            return "Failed: VirtualProtect denied the patch.";
        for (unsigned j = 0; j < sizeof patch; j++)
            p[j] = patch[j];
        BOOL restored = VirtualProtect(p, sizeof patch, old, &tmp);
        if (!FlushInstructionCache(GetCurrentProcess(), p, sizeof patch))
            return "Patch written, but instruction cache flush failed.";
        if (!restored)
            return "Patch written, but page protection restore failed.";
        return "Player damage patch applied.";
    }
    return "Skipped: executable .text section missing.";
}
static BOOL option(const WCHAR *path, const WCHAR *section, const WCHAR *key,
                   const WCHAR *fallback) {
    WCHAR value[16];
    GetPrivateProfileStringW(section, key, fallback, value, 16, path);
    return !lstrcmpiW(value, L"true") || !lstrcmpW(value, L"1");
}
static void write_line(HANDLE file, const char *text) {
    DWORD written;
    WriteFile(file, text, lstrlenA(text), &written, nullptr);
    WriteFile(file, "\r\n", 2, &written, nullptr);
}
// CREATE_NEW protects user edits, including when two loaders start together.
static void create_defaults(const WCHAR *path) {
    static constexpr char defaults[] =
        "; 30XX - No Health Damage\r\n"
        "; by eqagunn - v1.0.0 (2026-12-25)\r\n"
        "; Save changes and restart the game to apply them.\r\n"
        "\r\n"
        "[Patches]\r\n"
        "; Prevent positive damage in the player's damage routine.\r\n"
        "NoHealthDamage=true\r\n"
        "\r\n"
        "[Misc]\r\n"
        "; Write the settings and patch result to a log beside the ASI at startup.\r\n"
        "LogFile=false\r\n";
    HANDLE file = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_NEW,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return;
    DWORD written;
    WriteFile(file, defaults, sizeof(defaults) - 1, &written, nullptr);
    CloseHandle(file);
}
static void install(HMODULE self) {
    BYTE *base = (BYTE *)GetModuleHandleW(L"30XX.exe");
    if (!base || base != (BYTE *)GetModuleHandleW(nullptr))
        return;
    WCHAR path[MAX_PATH];
    DWORD n = GetModuleFileNameW(self, path, MAX_PATH);
    if (n < 5 || n >= MAX_PATH || path[n - 4] != L'.')
        return;
    path[n - 3] = 'i';
    path[n - 2] = 'n';
    path[n - 1] = 'i';
    create_defaults(path);
    BOOL health = option(path, L"Patches", L"NoHealthDamage", L"true");
    BOOL logging = option(path, L"Misc", L"LogFile", L"false");
    const char *status = health ? apply_health(base) : "Patch disabled by configuration.";
    if (!logging)
        return;
    path[n - 3] = 'l';
    path[n - 2] = 'o';
    path[n - 1] = 'g';
    HANDLE file = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return;
    write_line(file, "30XX - No Health Damage 1.0.0 (x64)");
    write_line(file, "LogFile=true");
    write_line(file, health ? "NoHealthDamage=true" : "NoHealthDamage=false");
    write_line(file, status);
    CloseHandle(file);
}
extern "C" BOOL WINAPI DllMain(HMODULE self, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH)
        install(self);
    return TRUE;
}
