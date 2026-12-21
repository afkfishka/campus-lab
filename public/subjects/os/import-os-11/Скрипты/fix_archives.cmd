@echo off
title LAB3517-REPORT
cd /d R:\
set PATH=C:\Windows\System32;C:\Windows;T:\
if exist R:\t1.7z del R:\t1.7z
if exist S:\tt.exe del S:\tt.exe
if exist U:\captured.txt del U:\captured.txt
call U:\stage_18.cmd
echo fix18>U:\stage.txt
call :wait
call U:\stage_21.cmd
echo fix21>U:\stage.txt
call :wait
call U:\stage_22.cmd
echo fix22>U:\stage.txt
call :wait
echo complete>U:\stage.txt
goto :eof
:wait
if exist U:\captured.txt del U:\captured.txt
:again
if exist U:\captured.txt goto :eof
timeout /t 1 /nobreak >nul
goto :again
