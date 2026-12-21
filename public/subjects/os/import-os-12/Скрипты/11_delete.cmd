@echo off
cls
@echo on
echo N|call V:\scripts\05_delete.cmd source\remove.txt
if exist source\remove.txt echo File still exists.
echo Y|call V:\scripts\05_delete.cmd source\remove.txt
if not exist source\remove.txt echo File removed.
@echo off
