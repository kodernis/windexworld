@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -Wpedantic src/*.c -o WindexWorld.exe
if errorlevel 1 (
    echo NOT OK
    pause >nul
    exit /b 1
)
echo OK
pause >nul
exit /b 0
