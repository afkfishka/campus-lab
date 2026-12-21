#!/bin/sh
set -eu

if [ "$(id -u)" -ne 0 ]
then
    echo 'Запустите: sudo sh install-auto.sh'
    exit 1
fi

cd "$(dirname "$0")"

if [ -d /run/systemd/system ]
then
    echo 'Найдена система systemd'
    sh ./install-systemd.sh
elif initctl version 2>/dev/null | grep -qi upstart
then
    echo 'Найдена система Upstart'
    install -m 755 server.py /usr/local/bin/lx5-echo.py
    install -m 644 lx5-echo.upstart.conf /etc/init/lx5-echo.conf
    initctl reload-configuration
    if initctl status lx5-echo | grep -q 'start/running'
    then
        initctl restart lx5-echo
    else
        initctl start lx5-echo
    fi
elif [ "$(ps -p 1 -o comm=)" = init ] && command -v update-rc.d >/dev/null 2>&1
then
    echo 'Найдена система SysV init'
    install -m 755 server.py /usr/local/bin/lx5-echo.py
    install -m 755 lx5-echo.init /etc/init.d/lx5-echo
    update-rc.d lx5-echo defaults
    service lx5-echo restart
else
    echo 'Неизвестная система инициализации'
    exit 1
fi
