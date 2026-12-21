# LX5. Создание и управление службами Linux

Источник: https://koroteev.site/os/2/1-init/

Полный текст заданий из сохранённой версии: https://web.archive.org/web/20260417115338id_/https://koroteev.site/os/2/1-init/

## Подготовка

В Linux Mint 20 нужна установленная система с `systemd`, а не только временный сеанс Live ISO. Сначала перенести все файлы этой папки в `~/lx5` виртуальной машины. В отчёт можно добавлять только настоящие скриншоты выполненных команд и их вывода.

Проверить наличие Python и systemd:

```bash
cd ~/lx5
python3 --version
systemctl --version
python3 -m py_compile server.py client.py
```

## Основное задание 1. Написать фоновый Python-скрипт

В первом терминале запустить TCP echo-server на локальном адресе `127.0.0.1:9988`:

```bash
cd ~/lx5
python3 server.py
```

Во втором терминале подключиться к нему:

```bash
cd ~/lx5
python3 client.py
python3 client.py "Привет от клиента LX5"
```

Клиент должен вывести одинаковый отправленный и полученный текст и сообщение «Проверка пройдена». В первом терминале завершить сервер клавишами `Ctrl+C`.

## Основное задание 2. Зарегистрировать службу с автозапуском

В установленной Linux Mint 20 применяется `systemd`. Инсталлятор копирует сервер в `/usr/local/bin/`, файл службы в `/etc/systemd/system/`, включает автозапуск и запускает службу.

```bash
cd ~/lx5
sudo sh install-systemd.sh
systemctl status lx5-echo.service
systemctl is-enabled lx5-echo.service
systemctl is-active lx5-echo.service
python3 client.py "Служба LX5 работает"
```

Проверить порт и журнал:

```bash
sudo ss -ltnp
journalctl -u lx5-echo.service -n 20 --no-pager
```

После сохранения данных можно перезагрузить именно установленную систему и убедиться, что служба стартовала сама:

```bash
sudo reboot
```

После загрузки снова открыть терминал:

```bash
systemctl is-enabled lx5-echo.service
systemctl is-active lx5-echo.service
python3 ~/lx5/client.py
```

## Самостоятельное задание 1. Перезапуск через две секунды

В `lx5-echo.service` заданы `Restart=on-failure` и `RestartSec=2`. Это означает повторный запуск через две секунды после аварийного завершения. Проверить сначала количество перезапусков:

```bash
systemctl show lx5-echo.service -p NRestarts
```

Завершить **только процесс учебной службы** сигналом `SIGKILL`:

```bash
sudo systemctl kill --signal=SIGKILL lx5-echo.service
```

Через несколько секунд ввести:

```bash
systemctl status lx5-echo.service
systemctl show lx5-echo.service -p NRestarts
python3 ~/lx5/client.py
```

Ожидается активная служба, увеличение счётчика `NRestarts` и успешный ответ echo-server. Если служба не восстановилась, посмотреть `journalctl -u lx5-echo.service -n 30 --no-pager`.

## Самостоятельное задание 2. Скрипт установки

Файл `install-systemd.sh` выполняет копирование и регистрацию службы одной командой. Для демонстрации управления службой:

```bash
sudo systemctl stop lx5-echo.service
systemctl is-active lx5-echo.service
sudo systemctl start lx5-echo.service
sudo systemctl restart lx5-echo.service
systemctl is-active lx5-echo.service
```

Проверить автозапуск:

```bash
systemctl is-enabled lx5-echo.service
```

Отключение и включение автозапуска, если требуется показать разницу:

```bash
sudo systemctl disable lx5-echo.service
systemctl is-enabled lx5-echo.service
sudo systemctl enable lx5-echo.service
systemctl is-enabled lx5-echo.service
```

## Самостоятельное задание 3 со звёздочкой. Определение инициализатора

Скрипт `install-auto.sh` выбирает `systemd`, `Upstart` или `SysV init`. Для `systemd` он вызывает обычный инсталлятор, для Upstart использует `lx5-echo.upstart.conf`, для SysV init использует `lx5-echo.init`.

```bash
cd ~/lx5
sudo sh install-auto.sh
systemctl status lx5-echo.service
```

В Linux Mint 20 ожидается выбор `systemd`. Варианты Upstart и SysV init подготовлены для учебного задания, но отдельно на этих системах не проверены.

## Контрольные вопросы

**1. Чем процесс-демон отличается от обычного процесса?**

Демон работает в фоновом режиме без обычного взаимодействия с терминалом. Он может выполнять системные задачи и запускаться при загрузке Linux.

**2. Какие основные программы управляют автозапуском систем Linux?**

Чаще всего используется `systemd`. В более старых системах встречаются `SysV init` и `Upstart`.

**3. Какие действия можно проделать с помощью команды systemctl?**

С её помощью можно запускать, останавливать, перезапускать службы, смотреть их состояние, включать или отключать автозапуск.

**4. Чем отличается включение и запуск службы?**

`systemctl enable` разрешает автоматический старт при загрузке системы, а `systemctl start` запускает службу прямо сейчас.

**5. Как зарегистрировать программу как службу операционной системы?**

Нужно создать файл `.service` с командой запуска в `/etc/systemd/system/`, выполнить `systemctl daemon-reload`, затем `systemctl enable` и `systemctl start`.

## Фактическое состояние

Эти файлы подготовлены как исходники для практики. Установка в VirtualBox, перезагрузка, проверка `systemctl` и настоящие скриншоты выполняются отдельно на Linux Mint 20. Без выполнения этих команд нельзя утверждать, что лабораторная уже завершена.
