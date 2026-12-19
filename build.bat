@echo off
setlocal EnableExtensions
cd /d "%~dp0"

set "ACTION=%~1"
if /I "%ACTION%"=="clean" goto clean
if "%ACTION%"=="" goto select
if /I "%ACTION%"=="test" goto select
echo error: unknown argument "%ACTION%" 1>&2
echo usage: build.bat [test ^| clean] 1>&2
exit /b 1

:select
where cl >nul 2>nul
if not errorlevel 1 goto msvc
where gcc >nul 2>nul
if not errorlevel 1 goto gcc
where clang >nul 2>nul
if not errorlevel 1 goto clang

echo error: no supported compiler was found. 1>&2
echo Install Visual Studio Build Tools ^(cl^) or MinGW-w64 ^(gcc^) first. 1>&2
echo See docs\05-building-the-interpreter.md for details. 1>&2
exit /b 1

:msvc
echo Building with MSVC...
cl /nologo /W4 /O1 /MT /D_CRT_SECURE_NO_WARNINGS /Fo:src\ /Fe:btwa.exe src\main.c src\program.c src\vm.c src\errors.c
if errorlevel 1 exit /b 1
goto built

:gcc
echo Building with GCC...
gcc -std=c99 -Wall -Wextra -Os -o btwa.exe src\main.c src\program.c src\vm.c src\errors.c
if errorlevel 1 exit /b 1
where strip >nul 2>nul
if not errorlevel 1 strip btwa.exe
goto built

:clang
echo Building with Clang...
clang -std=c99 -Wall -Wextra -Os -o btwa.exe src\main.c src\program.c src\vm.c src\errors.c
if errorlevel 1 exit /b 1
where strip >nul 2>nul
if not errorlevel 1 strip btwa.exe
goto built

:built
if /I "%ACTION%"=="test" goto test
exit /b 0

:test
powershell -NoProfile -ExecutionPolicy Bypass -File "tests\run_tests.ps1"
exit /b %errorlevel%

:clean
del /q btwa.exe 2>nul
del /q src\*.obj 2>nul
del /q src\*.o 2>nul
exit /b 0
