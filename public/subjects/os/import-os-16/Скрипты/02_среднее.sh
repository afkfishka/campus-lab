#!/bin/bash
echo "(C) Игорь Никитенко, группа: 3502"
if [ -n "$1" ] && [ -n "$2" ]; then
    a="$1"
    b="$2"
else
    read -p "Введите a: " a
    read -p "Введите b: " b
fi
awk -v a="$a" -v b="$b" 'BEGIN {
    printf "Среднее арифметическое = %.2f\n", (a + b) / 2
}'
