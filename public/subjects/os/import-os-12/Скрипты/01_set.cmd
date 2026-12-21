@echo off
cls
@echo on
set | findstr /B /I "ComSpec= OS= NUMBER_OF_PROCESSORS= PROCESSOR_ARCHITECTURE= SystemRoot="
set "LAB_DIR=V:\work"
echo %LAB_DIR%
cd /d %LAB_DIR%
cd
@echo off
