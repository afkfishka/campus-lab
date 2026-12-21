@echo off
cls
@echo on
copy b.txt c.txt
type c.txt
copy /y a.txt c.txt
type c.txt
copy /y a.txt+b.txt c.txt
type c.txt
copy *.txt d.txt
type d.txt
@echo off
