#!/bin/bash
echo "(C) Игорь Никитенко, группа: 3502"
if [ "$#" -ne 1 ] || [ -z "$1" ]
then
  echo "Укажите непустую подстроку в параметре"
  exit 1
fi
echo "Введите первую строку:"
read -r first
echo "Введите вторую строку:"
read -r second
clean_first=${first//"$1"/ }
clean_second=${second//"$1"/ }
read -r -a words1 <<< "$clean_first"
read -r -a words2 <<< "$clean_second"
result=""
i=0
while [ "$i" -lt "${#words1[@]}" ] || [ "$i" -lt "${#words2[@]}" ]
do
  if [ "$i" -lt "${#words1[@]}" ]
  then
    result="$result ${words1[i]}"
  fi
  if [ "$i" -lt "${#words2[@]}" ]
  then
    result="$result ${words2[i]}"
  fi
  i=$((i + 1))
done
echo "Первая строка: $first"
echo "Вторая строка: $second"
echo "Новая строка: ${result# }"
