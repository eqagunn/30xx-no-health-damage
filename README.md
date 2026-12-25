# 30XX - No Health Damage

by **eqagunn** - v1.0.0 (2026-12-25)

## Description

Prevents incoming hits from reducing player health in 30XX. The plugin sends positive damage through the game's zero-damage path and leaves healing unchanged. It does not refill missing health. Scripted deaths and health costs handled elsewhere may still apply.

## Installation

1. Close the game and open the folder containing `30XX.exe`.
2. If you already have a working x64 ASI loader, keep it. Otherwise, download [Ultimate ASI Loader x64](https://github.com/ThirteenAG/Ultimate-ASI-Loader/releases) separately and place it beside the executable as `dinput8.dll`. Avoid overwriting an existing DLL.
3. Copy `30XXNoHealthDamage.asi` and `30XXNoHealthDamage.ini` from the Windows release into the same folder.
4. Launch the game. The patch is enabled by default.

## Configuration

Edit `30XXNoHealthDamage.ini` and restart the game. If the INI is missing, the plugin creates it with the following defaults when the folder is writable.

```ini
[Patches]
NoHealthDamage=true

[Misc]
LogFile=false
```

- **NoHealthDamage** — Set to `false` to restore normal damage.
- **LogFile** — Set to `true` to write the settings and patch result to `30XXNoHealthDamage.log` beside the ASI. Each logged launch replaces the previous log.

## Compatibility

For offline play on Windows x64. The plugin scans the running game for one matching damage routine. If the pattern is missing or ambiguous, the plugin skips the patch. The executable on disk stays unchanged.

The checked executable imports `dinput8.dll`, `xinput1_3.dll` and `d3d9.dll`. These are potential loader names. Use only one.

## Uninstallation

Close the game and remove `30XXNoHealthDamage.asi`, `30XXNoHealthDamage.ini` and the optional log. Keep the loader if other plugins use it.

## Building from source

Install Visual Studio 2022 with Desktop development with C++ and the Windows SDK. Run `build.bat` from an **x64 Native Tools Command Prompt for VS 2022** in the repository folder.

The script compiles the C++17 plugin and version resource, then copies the INI, license and release documentation into `build`. It copies `readme-release.htm` as `readme.htm`.

## Credits

[Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) by ThirteenAG is available separately.

## License

MIT License. See the included [LICENSE](LICENSE) file.
