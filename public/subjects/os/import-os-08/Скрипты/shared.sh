#!/bin/bash
folder="/tmp/lx7-shared-$UID"
mkdir "$folder" || exit 1
chmod 777 "$folder"
ls -ld "$folder"
