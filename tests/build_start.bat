@echo off
setlocal
set VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat
if not exist "%VCVARS%" set VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat
call "%VCVARS%" >nul 2>nul || exit /b 1
cd /d "%~dp0"
if not exist out\old mkdir out\old
if not exist out\new mkdir out\new
set CC=cl /nologo /MT /std:c++20 /EHsc /W4 /WX /utf-8 /I..\third_party
(%CC% /LD /DSTANDIN /DOLD /Foout\old\ /Fe:out\old\addon-packs.asi start.cpp && %CC% /LD /DSTANDIN /Foout\new\ /Fe:out\new\addon-packs.asi start.cpp && %CC% /Foout\ /Fe:out\start.exe start.cpp) >out\build_start.log || (type out\build_start.log & exit /b 1)
cd out
.\start.exe
