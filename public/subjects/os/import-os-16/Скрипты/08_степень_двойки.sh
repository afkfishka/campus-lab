#!/bin/bash
echo "(C) Игорь Никитенко, группа: 3502"
if [ -n "$1" ]; then
    N="$1"
else
    read -p "Введите N (степень числа 2): " N
fi
if [ "$N" -lt 1 ]; then
    echo "Ошибка: N должно быть положительной степенью 2"
    exit 1
fi
K=0
while [ "$N" -gt 1 ]; do
    if [ "$((N % 2))" -ne 0 ]; then
        echo "Ошибка: N должно быть положительной степенью 2"
        exit 1
    fi
    N=$((N / 2))
    K=$((K + 1))
done
echo "Показатель степени K = $K"
