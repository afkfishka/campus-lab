#!/bin/bash
umask 077
folder="$HOME/lx7/clock"
archive="$HOME/lx7/old-clock"
mkdir -p "$folder" "$archive" || exit 1
find "$folder" -maxdepth 1 -type f -name '????-??-??_??-??-??.txt' -mmin +17 -exec mv -n -t "$archive" {} +
