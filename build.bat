@echo off
rem Build btwa.exe on Windows 10/11 with MSVC (cl), MinGW-w64 (gcc), or clang.
rem Usage: build.bat [test | clean]
setlocal EnableExtensions
cd /d "%~dp0"

set "SRC=src\main.c src\program.c src\vm.c src\errors.c"
set "OBJ=main.obj program.obj vm.obj errors.obj"

if /i "%~1"=="clean" goto :clean
if /i "%~1"=="" goto :build
if /i "%~1"=="test" goto :build
echo usage: build.bat [test^|clean] 1>&2
exit /b 1

:clean
del /q btwa.exe 2>nul
del /q *.obj *.o 2>nul
del /q src\*.obj src\*.o 2>nul
exit /b 0

:build
where cl >nul 2>nul
if not errorlevel 1 goto :msvc
where gcc >nul 2>nul
if not errorlevel 1 goto :gcc
where clang >nul 2>nul
if not errorlevel 1 goto :clang
echo error: no C compiler found. Install Visual Studio Build Tools ^(open the x64 Native Tools Command Prompt^) or MinGW-w64, and make sure cl, gcc, or clang is in PATH. 1>&2
exit /b 1

:msvc
cl /nologo /W4 /O1 /MT /D_CRT_SECURE_NO_WARNINGS %SRC% /Fe:btwa.exe
if errorlevel 1 exit /b 1
del /q %OBJ% 2>nul
goto :built

:gcc
gcc -std=c99 -Wall -Wextra -Os -o btwa.exe %SRC%
if errorlevel 1 exit /b 1
where strip >nul 2>nul
if not errorlevel 1 strip btwa.exe
goto :built

:clang
clang -std=c99 -Wall -Wextra -Os -o btwa.exe %SRC%
if errorlevel 1 exit /b 1
where strip >nul 2>nul
if not errorlevel 1 strip btwa.exe
goto :built

:built
if /i "%~1"=="test" goto :test
exit /b 0

:test
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tests\run_tests.ps1"
exit /b %errorlevel%
