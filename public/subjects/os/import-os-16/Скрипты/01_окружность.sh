#!/bin/bash
echo "(C) Игорь Никитенко, группа: 3502"
if [ -n "$1" ]; then
    R="$1"
else
    read -p "Введите радиус R: " R
fi
awk -v r="$R" 'BEGIN {
    pi = 3.14159265358979
    printf "Длина окружности L = %.2f\n", 2 * pi * r
    printf "Площадь круга S = %.2f\n", pi * r * r
}'
