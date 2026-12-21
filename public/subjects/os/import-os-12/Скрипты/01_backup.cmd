@echo off
if "%~4"=="" (
    echo Usage: 01_backup source1 source2 extension destination
    exit /b 1
)
if not exist "%~1\" exit /b 1
if not exist "%~2\" exit /b 1
if not exist "%~4\" md "%~4"
if not exist "%~4\first\" md "%~4\first"
if not exist "%~4\second\" md "%~4\second"
xcopy "%~1\*.%~3" "%~4\first\" /Y /I
if errorlevel 1 exit /b 1
xcopy "%~2\*.%~3" "%~4\second\" /Y /I
if errorlevel 1 exit /b 1
echo Backup complete.
