#!/bin/bash
umask 077
folder="$HOME/lx7/clock"
mkdir -p "$folder" || exit 1
DATE=$(date +%F_%H-%M-%S)
set -o noclobber
echo "$DATE" > "$folder/$DATE.txt"
