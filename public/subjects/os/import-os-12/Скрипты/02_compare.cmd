@echo off
if "%~1"=="" (
    echo Usage: 02_compare filename
    exit /b 1
)
if not "%~1"=="%~nx1" exit /b 1
if not exist "%TEMP%\%~1" (
    echo File not found in TEMP.
    exit /b 1
)
if not exist "%~1" (
    echo Local file not found.
    exit /b 1
)
echo Temporary file found.
fc "%~1" "%TEMP%\%~1"
