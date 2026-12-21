#!/bin/bash
if [ -z "$1" ]
then
  echo "Укажите имя файла"
  exit 1
fi
echo "Введите текст:"
read -r text
echo "$text" > "$1"
date >> "$1"
cat "$1"
