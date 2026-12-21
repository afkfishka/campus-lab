@echo off
cls
@echo on
call V:\scripts\03_copy.cmd source\sample.txt dest
type dest\sample.txt
call V:\scripts\03_copy.cmd source\sample.txt demo
type demo\sample.txt
@echo off
