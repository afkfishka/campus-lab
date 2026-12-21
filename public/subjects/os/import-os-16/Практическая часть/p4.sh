#!/bin/bash
mkdir -p "$HOME/scripts"
for file in "$HOME"/*.sh
do
  if [ -f "$file" ]
  then
    if cp "$file" "$HOME/scripts/"
    then
      chmod a+r "$HOME/scripts/$(basename "$file")"
    fi
  fi
done
