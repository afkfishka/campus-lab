@echo off
if "%~2"=="" (
    echo Usage: 03_copy file destination
    exit /b 1
)
if not exist "%~1" (
    echo Source not found.
    exit /b 1
)
if exist "%~1\" exit /b 1
if not exist "%~2\" (
    echo Destination not found.
    exit /b 1
)
if exist "%~2\%~nx1" (
    echo Warning: file already exists. Copy cancelled.
    exit /b 2
)
copy "%~1" "%~2\"
if errorlevel 1 exit /b 1
echo Copy complete.
