@echo off
set "EXE_PATH=build\debug\out\TEST_GAME.exe"

call build.bat

cls

if not exist %EXE_PATH% (
    echo ** Executable not found **
    pause
    exit /b 1
)

%EXE_PATH%
pause