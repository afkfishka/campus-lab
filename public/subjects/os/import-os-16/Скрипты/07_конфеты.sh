#!/bin/bash
echo "(C) Игорь Никитенко, группа: 3502"
if [ -n "$1" ]; then
    price="$1"
else
    read -p "Введите цену 1 кг конфет: " price
fi
awk -v price="$price" 'BEGIN {
    for (i = 1; i <= 10; i++) {
        printf "%d кг = %.2f руб.\n", i, i * price
    }
}'
