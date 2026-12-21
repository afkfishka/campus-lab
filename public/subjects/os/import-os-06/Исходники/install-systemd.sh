#!/bin/sh
set -eu

if [ "$(id -u)" -ne 0 ]
then
    echo 'Запустите: sudo sh install-systemd.sh'
    exit 1
fi

if [ ! -d /run/systemd/system ]
then
    echo 'Система не запущена через systemd'
    exit 1
fi

cd "$(dirname "$0")"
install -m 755 server.py /usr/local/bin/lx5-echo.py
install -m 644 lx5-echo.service /etc/systemd/system/lx5-echo.service
systemctl daemon-reload
systemctl enable lx5-echo.service
systemctl restart lx5-echo.service
systemctl status --no-pager lx5-echo.service
