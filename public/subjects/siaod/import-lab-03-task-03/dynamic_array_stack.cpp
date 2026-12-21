#include <iostream>
#include <limits>
#define NOMINMAX
#include <windows.h>

using namespace std;

struct Stack {
    double* data;
    int size;
    int capacity;
};

void init(Stack& s) {
    s.capacity = 2;
    s.size = 0;
    s.data = new double[s.capacity];
}

void add(Stack& s) {
    double x;
    cout << "Введите вещественное число: ";
    if (!(cin >> x)) {
        cout << "Неверное число!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (s.size == s.capacity) {
        int newCapacity = s.capacity * 2;
        double* temp = new double[newCapacity];

        for (int i = 0; i < s.size; i++) {
            temp[i] = s.data[i];
        }

        delete[] s.data;
        s.data = temp;
        s.capacity = newCapacity;
    }

    s.data[s.size] = x;
    s.size++;
    cout << "Элемент добавлен в стек.\n";
}

void removeTop(Stack& s) {
    if (s.size == 0) {
        cout << "Стек пустой!\n";
        return;
    }

    cout << "Удалён элемент: " << s.data[s.size - 1] << '\n';
    s.size--;
}

void top(Stack s) {
    if (s.size == 0) {
        cout << "Стек пустой!\n";
        return;
    }

    cout << "Вершина стека: " << s.data[s.size - 1] << '\n';
}

void show(Stack s) {
    if (s.size == 0) {
        cout << "Стек пустой!\n";
        return;
    }

    cout << "Стек (с вершины вниз):\n";
    for (int i = s.size - 1; i >= 0; i--) {
        cout << s.data[i] << '\n';
    }
    cout << "Количество элементов: " << s.size << '\n';
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Stack s;
    init(s);

    int choice;
    do {
        cout << "\n===== СТЕК ВЕЩЕСТВЕННЫХ ЧИСЕЛ =====\n";
        cout << "1. Добавить элемент\n";
        cout << "2. Удалить вершину\n";
        cout << "3. Показать вершину\n";
        cout << "4. Показать весь стек\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) break;

        switch (choice) {
            case 1: add(s); break;
            case 2: removeTop(s); break;
            case 3: top(s); break;
            case 4: show(s); break;
            case 0: cout << "Выход.\n"; break;
            default: cout << "Неверный пункт меню!\n";
        }
    } while (choice != 0);

    delete[] s.data;
    return 0;
}
