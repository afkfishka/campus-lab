#define NOMINMAX
#include <windows.h>
#ifdef max
#undef max
#endif
#include <iostream>
#include <limits>

using namespace std;

const int STACK_SIZE = 100;

bool push(double stack[], int& top, double value)
{
    if (top == STACK_SIZE - 1)
        return false;

    top++;
    stack[top] = value;
    return true;
}

bool pop(double stack[], int& top, double& value)
{
    if (top == -1)
        return false;

    value = stack[top];
    top--;
    return true;
}

bool getTop(const double stack[], int top, double& value)
{
    if (top == -1)
        return false;

    value = stack[top];
    return true;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    double stack[STACK_SIZE];
    int top = -1;
    int choice = -1;
    double value;

    while (choice != 0)
    {
        cout << endl;
        cout << "1. Добавить элемент" << endl;
        cout << "2. Удалить элемент" << endl;
        cout << "3. Показать вершину стека" << endl;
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
            if (push(stack, top, value))
                cout << "Элемент добавлен." << endl;
            else
                cout << "Стек заполнен." << endl;
        }
        else if (choice == 2)
        {
            if (pop(stack, top, value))
                cout << "Удалён элемент: " << value << endl;
            else
                cout << "Стек пуст." << endl;
        }
        else if (choice == 3)
        {
            if (getTop(stack, top, value))
                cout << "Вершина стека: " << value << endl;
            else
                cout << "Стек пуст." << endl;
        }
        else if (choice != 0)
            cout << "Нет такого пункта." << endl;
    }

    return 0;
}
