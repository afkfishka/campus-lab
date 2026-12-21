#!/bin/bash
set -e
echo "Текущий каталог:"
pwd
echo "Список файлов:"
ls -la
echo "Содержимое data.txt:"
cat data.txt
echo "Количество строк:"
wc -l data.txt
