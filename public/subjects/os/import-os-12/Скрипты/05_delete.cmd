@echo off
if "%~1"=="" (
    echo Usage: 05_delete file
    exit /b 1
)
if not exist "%~1" (
    echo File not found.
    exit /b 1
)
if exist "%~1\" (
    echo Specify a file.
    exit /b 1
)
set "answer="
set /p "answer=Delete file? [Y/N]: "
if /i not "%answer%"=="Y" (
    echo Cancelled.
    exit /b 0
)
del "%~1"
if exist "%~1" exit /b 1
echo File deleted.
