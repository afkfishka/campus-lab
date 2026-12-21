#!/bin/bash
if [ "$1" != "lx7student" ]
then
    echo "Usage: bash add_user.sh lx7student"
    exit 1
fi

if id "$1" >/dev/null 2>&1
then
    echo "User already exists"
    exit 1
fi

sudo useradd -m "$1" || exit 1
sudo passwd "$1"
