@echo off
setlocal
set VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat
if not exist "%VCVARS%" set VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat
call "%VCVARS%" >nul 2>nul || exit /b 1
cd /d "%~dp0"
if not exist build mkdir build
set SDK=third_party\vicehook-sdk
cl /nologo /O2 /MT /std:c++20 /EHsc /W4 /WX /utf-8 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /D_CRT_SECURE_NO_WARNINGS /LD /I%SDK%\inc /Ithird_party /Fobuild\ /Fe:build\HomeInvasions.asi src\homeinvasions.cpp /link %SDK%\lib\ViceHook.lib user32.lib || exit /b 1
echo OK
