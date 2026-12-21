#!/bin/bash
echo "(C) Игорь Никитенко, группа: 3502"
if [ -n "$1" ]; then
    year="$1"
else
    read -p "Введите год: " year
fi
colors=(зеленой красной желтой белой черной)
animals=(крысы коровы тигра зайца дракона змеи лошади овцы обезьяны курицы собаки свиньи)
offset=$(((year - 1984) % 60))
if [ "$offset" -lt 0 ]; then
    offset=$((offset + 60))
fi
color=$(( offset/12 ))
animal=$(( offset%12 ))
echo "$year — год ${colors[color]} ${animals[animal]}"
