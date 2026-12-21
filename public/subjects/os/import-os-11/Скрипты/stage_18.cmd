@echo off
cls
@echo on
7z a -bso1 -bsp0 t1.7z tt.doc
dir tt.doc t1.7z
@echo off
