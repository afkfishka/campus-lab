import socket
import sys


message = sys.argv[1] if len(sys.argv) > 1 else 'Проверка LX5'
data = message.encode('utf-8')

with socket.create_connection(('127.0.0.1', 9988), timeout=5) as connection:
    connection.settimeout(5)
    connection.sendall(data)
    connection.shutdown(socket.SHUT_WR)

    result = b''
    while len(result) < len(data):
        part = connection.recv(1024)
        if not part:
            break
        result += part

print('Отправлено:', message)
print('Получено:', result.decode('utf-8'))

if result != data:
    raise SystemExit('Ошибка: ответ сервера отличается от запроса')

print('Проверка пройдена')
