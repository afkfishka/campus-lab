#!/bin/bash
echo "(C) Игорь Никитенко, группа: 3502"
echo "Подходящие пары двузначных чисел:"
for (( a=10; a<=99; a++ )); do
    for (( b=10; b<=99; b++ )); do
        number=$(( a*100+b ))
        product=$(( a*b ))
        if (( number%product==0 )); then
            echo "$a и $b: $number / $product = $(( number/product ))"
        fi
    done
done
