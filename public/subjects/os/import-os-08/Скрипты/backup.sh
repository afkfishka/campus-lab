#!/bin/bash
umask 077
folder="$HOME/lx7-backups"
mkdir -p "$folder" || exit 1

if [ ! -d "$HOME/lx7" ]
then
    echo "Missing lx7 folder"
    exit 1
fi

archive=$(mktemp "$folder/lx7-$(date +%F_%H-%M-%S)-XXXXXX") || exit 1
tar -czf "$archive" -C "$HOME" lx7 || exit 1
tar -tzf "$archive" || exit 1
mv -n "$archive" "$archive.tar.gz" || exit 1
echo "$archive.tar.gz"
