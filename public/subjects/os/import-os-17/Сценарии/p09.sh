#!/bin/bash
who | cut -d ' ' -f 1 | sort -u > before.txt
echo "Ожидаю новых пользователей. Остановить: Ctrl+C"
while true
do
  sleep 15
  who > now.txt
  while read -r user rest
  do
    if ! grep -Fxq -- "$user" before.txt
    then
      echo "$user $rest"
    fi
  done < now.txt
  cut -d ' ' -f 1 now.txt | sort -u > before.txt
done
