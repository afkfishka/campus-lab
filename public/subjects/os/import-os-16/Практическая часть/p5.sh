#!/bin/bash
select month in Январь Февраль Март Апрель Май Июнь Июль Август Сентябрь Октябрь Ноябрь Декабрь
do
  case "$month" in
    Февраль) echo 28 ;;
    Апрель|Июнь|Сентябрь|Ноябрь) echo 30 ;;
    "") echo "Выберите месяц из списка"
        continue ;;
    *) echo 31 ;;
  esac
  break
done
