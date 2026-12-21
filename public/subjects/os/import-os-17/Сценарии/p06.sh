#!/bin/bash
echo "Введите два целых числа:"
read -r a b
echo "Сумма: $((a+b))"
echo "Произведение: $((a*b))"
if [ "$b" -ne 0 ]
then
  echo "Частное: $((a/b))"
  echo "Остаток: $((a%b))"
else
  echo "Делить на ноль нельзя"
fi
