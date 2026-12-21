#!/bin/bash
echo "Введите строку для поиска:"
read -r search
grep -F -- "$search" "$1"
