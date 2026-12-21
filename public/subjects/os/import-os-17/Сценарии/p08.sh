#!/bin/bash
echo "Введите имена пользователей:"
read -r names
who | cut -d ' ' -f 1 | sort -u > sessions.txt
for name in $names
do
  grep -Fx -- "$name" sessions.txt
done
