#!/bin/bash
if [ -z "$1" ]
then
  echo "Ошибка: пропущен параметр"
  exit 1
fi
case "$1" in
  Россия) echo "Москва" ;;
  Иран) echo "Тегеран" ;;
  *) echo "Не знаю" ;;
esac
