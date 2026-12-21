@echo off
cls
@echo on
call V:\scripts\01_backup.cmd src1 src2 txt backup_new
call V:\scripts\01_backup.cmd src1 src2 log backup_new
dir /s /b backup_new
@echo off
