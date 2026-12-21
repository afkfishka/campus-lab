@echo off
title LAB2-3517
cd /d V:\work
call V:\netconfig.cmd
set TEMP=W:\
set TMP=W:\
if exist V:\captured.txt del V:\captured.txt
call V:\01_set.cmd
echo 01_set>V:\stage.txt
call :wait
call V:\02_cmd.cmd
echo 02_cmd>V:\stage.txt
call :wait
call V:\03_files.cmd
echo 03_files>V:\stage.txt
call :wait
call V:\04_chkdsk.cmd
echo 04_chkdsk>V:\stage.txt
call :wait
call V:\05_convert.cmd
echo 05_convert>V:\stage.txt
call :wait
call V:\06_print.cmd
echo 06_print>V:\stage.txt
call :wait
call V:\07_backup.cmd
echo 07_backup>V:\stage.txt
call :wait
call V:\08_compare.cmd
echo 08_compare>V:\stage.txt
call :wait
call V:\09_copy.cmd
echo 09_copy>V:\stage.txt
call :wait
call V:\10_move.cmd
echo 10_move>V:\stage.txt
call :wait
call V:\11_delete.cmd
echo 11_delete>V:\stage.txt
call :wait
call V:\12_report.cmd
echo 12_report>V:\stage.txt
call :wait
call V:\13_inventory.cmd
echo 13_inventory>V:\stage.txt
call :wait
echo complete>V:\stage.txt
goto :eof
:wait
if exist V:\captured.txt del V:\captured.txt
:again
if exist V:\captured.txt goto :eof
timeout /t 1 /nobreak >nul
goto :again
