@echo off
if "%~1"=="" (
    echo Usage: 06_report network_directory
    exit /b 1
)
if not exist "%~1\" (
    echo Network directory unavailable.
    exit /b 1
)
if not exist "reports\" md reports
set "report=reports\%COMPUTERNAME%.txt"
echo Computer: %COMPUTERNAME% > "%report%"
echo Date: %DATE% %TIME% >> "%report%"
for %%D in (A B C D E F G H I J K L M N O P Q R S T U V W X Y Z) do (
    if exist %%D:\ (
        echo ==== %%D: ==== >> "%report%"
        dir %%D:\ /a >> "%report%" 2>&1
        echo Drive %%D: recorded.
    )
)
copy /y "%report%" "%~1\%COMPUTERNAME%.txt" >nul
if errorlevel 1 (
    echo Network copy failed.
    exit /b 1
)
fc /b "%report%" "%~1\%COMPUTERNAME%.txt" >nul
if errorlevel 1 exit /b 1
echo Network report copied and verified.
