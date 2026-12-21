@echo off
cls
@echo off
echo call V:\scripts\06_report.cmd "network directory"
call V:\scripts\06_report.cmd "%NETDEST%"
if errorlevel 1 (
    echo Network test failed
) else (
    echo Network test passed.
)
dir /b reports
dir /b network
@echo off
