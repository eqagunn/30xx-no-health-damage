@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
rc /nologo /fo build\mod.res 30XXNoHealthDamage.rc || exit /b 1
cl /nologo /std:c++17 /O2 /W4 /MT /LD /EHsc /Fobuild\mod.obj 30XXNoHealthDamage.cpp build\mod.res /link /MACHINE:X64 /OUT:build\30XXNoHealthDamage.asi || exit /b 1
copy /y 30XXNoHealthDamage.ini build\ >nul || exit /b 1
copy /y readme-release.htm build\readme.htm >nul || exit /b 1
copy /y LICENSE build\ >nul || exit /b 1
echo Release files are in build.
