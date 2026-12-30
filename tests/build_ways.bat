@echo off
setlocal
set VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat
if not exist "%VCVARS%" set VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat
call "%VCVARS%" >nul 2>nul || exit /b 1
cd /d "%~dp0"
if not exist out mkdir out
cl /nologo /O2 /MT /std:c++20 /EHsc /W4 /utf-8 /DNOMINMAX /Foout\ /Fe:out\ways.exe ways.cpp >out\build.log || (type out\build.log & exit /b 1)
out\ways.exe %1 %2
