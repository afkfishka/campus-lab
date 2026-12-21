#!/bin/bash
echo "(C) Игорь Никитенко, группа: 3502"
if [ -n "$1" ] && [ -n "$2" ]; then
    A="$1"
    B="$2"
else
    read -p "Введите A: " A
    read -p "Введите B (больше A): " B
fi
if (( A>=B )); then
    echo "Ошибка: A должно быть меньше B"
    exit 1
fi
echo "Числа от A до B:"
for (( i=A; i<=B; i++ )); do
    printf "%s " "$i"
done
echo
N=$(( B-A+1 ))
echo "Количество N = $N"
