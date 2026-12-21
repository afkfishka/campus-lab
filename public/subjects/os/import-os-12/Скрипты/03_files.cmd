@echo off
cls
@echo on
echo Test>demo\a.txt
copy demo\a.txt demo\b.txt
dir /b demo
xcopy demo demo_copy\ /E /I /Y
del demo_copy\b.txt
dir /b demo_copy
del demo_copy\a.txt
rd demo_copy
if not exist demo_copy echo Directory removed
@echo off
