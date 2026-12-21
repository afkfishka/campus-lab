@echo off
cls
@echo on
copy a.txt S:\
type S:\a.txt
copy a.txt S:\z.txt
type S:\z.txt
@echo off
