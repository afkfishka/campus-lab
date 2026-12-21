@echo off
cls
@echo on
7z a -bso1 -bsp0 cc.7z c.txt
dir c.txt cc.7z
@echo off
