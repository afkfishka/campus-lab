#define NOMINMAX
#include <windows.h>
#ifdef max
#undef max
#endif
#include <iostream>
#include <limits>

using namespace std;

const int QUEUE_SIZE = 100;

bool enqueue(double queue[], int& rear, int& count, double value)
{
    if (count == QUEUE_SIZE)
        return false;

    rear = (rear + 1) % QUEUE_SIZE;
    queue[rear] = value;
    count++;
    return true;
}

bool dequeue(double queue[], int& front, int& rear, int& count, double& value)
{
    if (count == 0)
        return false;

    value = queue[front];
    front = (front + 1) % QUEUE_SIZE;
    count--;

    if (count == 0)
    {
        front = 0;
        rear = -1;
    }

    return true;
}

int queueLength(int count)
{
    return count;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    double queue[QUEUE_SIZE];
    int front = 0;
    int rear = -1;
    int count = 0;
    int choice = -1;
    double value;

    while (choice != 0)
    {
        cout << endl;
        cout << "1. Добавить элемент" << endl;
        cout << "2. Удалить элемент" << endl;
        cout << "3. Длина очереди" << endl;
        cout << "0. Выход" << endl;
        cout << "Выбор: ";

        if (!(cin >> choice))
        {
            if (cin.eof())
                break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Введите номер пункта." << endl;
            continue;
        }

        if (choice == 1)
        {
            cout << "Введите вещественное число: ";
            if (!(cin >> value))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Некорректное число." << endl;
                continue;
            }
            if (enqueue(queue, rear, count, value))
                cout << "Элемент добавлен." << endl;
            else
                cout << "Очередь заполнена." << endl;
        }
        else if (choice == 2)
        {
            if (dequeue(queue, front, rear, count, value))
                cout << "Удалён элемент: " << value << endl;
            else
                cout << "Очередь пуста." << endl;
        }
        else if (choice == 3)
            cout << "Длина очереди: " << queueLength(count) << endl;
        else if (choice != 0)
            cout << "Нет такого пункта." << endl;
    }

    return 0;
}
