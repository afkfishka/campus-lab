@echo off
cls
@echo on
md demo
cd demo
chdir ..
cmd /c echo Child CMD started
cmd /c exit /b 7
echo Exit code: %errorlevel%
date /t
color 1f
color 07
echo Press any key | pause
call :example
goto :end
:example
echo CALL works
exit /b 0
:end
@echo off
