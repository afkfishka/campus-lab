@echo off
cls
@echo on
S:
tt.exe -y
dir tt.doc
fc /b tt.doc R:\tt.doc
cd /d R:\
@echo off
