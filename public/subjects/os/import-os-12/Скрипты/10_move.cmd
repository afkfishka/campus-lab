@echo off
cls
@echo on
echo N|call V:\scripts\04_move.cmd source\move.txt dest
if exist source\move.txt echo Source still exists.
if exist dest\move.txt echo Destination copy exists.
echo Y|call V:\scripts\04_move.cmd source\move.txt demo
if not exist source\move.txt echo Source removed.
type demo\move.txt
@echo off
