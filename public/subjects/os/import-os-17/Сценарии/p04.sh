#!/bin/bash
if [ -z "$1" ] || [ ! -f "$2" ]
then
  echo "Укажите выходной и существующий исходный файл"
  exit 1
fi
if [ "$1" -ef "$2" ]
then
  echo "Файлы должны быть разными"
  exit 1
fi
echo "Введите текст в начало:"
read -r first
echo "Введите текст в конец:"
read -r last
echo "$first" > "$1"
cat "$2" >> "$1"
echo "$last" >> "$1"
cat "$1"
