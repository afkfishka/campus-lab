@echo off
if "%~2"=="" (
    echo Usage: 04_move file destination
    exit /b 1
)
if not exist "%~1" exit /b 1
if exist "%~1\" exit /b 1
if not exist "%~2\" exit /b 1
if exist "%~2\%~nx1" (
    echo Destination file exists.
    exit /b 2
)
copy "%~1" "%~2\"
if errorlevel 1 exit /b 1
fc /b "%~1" "%~2\%~nx1" >nul
if errorlevel 1 exit /b 1
set "answer="
set /p "answer=Delete source file? [Y/N]: "
if /i not "%answer%"=="Y" (
    echo Source kept.
    exit /b 0
)
del "%~1"
if exist "%~1" exit /b 1
echo Move complete.
