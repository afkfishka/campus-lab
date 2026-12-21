@echo off
if "%~1"=="" (
    echo Usage: 07_inventory directory
    exit /b 1
)
if not exist "%~1\" (
    echo Directory not found.
    exit /b 1
)
if not exist "logs\" md logs
echo Text files in "%~1" > logs\inventory.txt
for /r "%~1" %%F in (*.txt) do if exist "%%F" echo %%~nxF %%~zF bytes >> logs\inventory.txt
type logs\inventory.txt
