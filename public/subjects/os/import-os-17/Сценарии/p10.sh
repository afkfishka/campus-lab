#!/bin/bash
start="$PWD"
for folder in "$start"/*
do
  if [ -d "$folder" ]
  then
    cd "$folder" || exit 1
    echo "Каталог: $folder"
    while true
    do
      trap 'exit' INT
      read -r -p '> ' command || exit
      trap '' INT
      eval "$command"
    done
  fi
done
