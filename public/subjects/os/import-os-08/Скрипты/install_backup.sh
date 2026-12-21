#!/bin/bash
read -r -p "Backup period in minutes (1-59): " period
case "$period" in
    [1-9]|[1-5][0-9]) ;;
    *) echo "Invalid period"
       exit 1 ;;
esac

if [ ! -f "$HOME/lx7/backup.sh" ]
then
    echo "Missing backup.sh in lx7"
    exit 1
fi

if ! old=$(LC_ALL=C crontab -l 2>&1)
then
    if echo "$old" | grep -q '^no crontab for '
    then
        old=""
    else
        echo "$old"
        exit 1
    fi
fi

if echo "$old" | grep -Fq 'lx7/backup.sh'
then
    echo "Backup job already exists. Use crontab -e to change it."
    exit 1
fi

line="*/$period * * * * /bin/bash \"\$HOME/lx7/backup.sh\""
if ! printf '%s\n%s\n' "$old" "$line" | crontab -
then
    exit 1
fi
crontab -l
