#include <iostream>
#include <fstream>
#include <vector>
#include <limits>
#define NOMINMAX
#include <windows.h>

using namespace std;

void createFile() {
    int n;
    cout << "Сколько чисел ввести? ";
    if (!(cin >> n) || n < 0) {
        cout << "Неверное количество чисел!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    vector<int> numbers;
    int x;
    int largest = 100;
    int deleted = 0;

    cout << "Введите " << n << " целых чисел:\n";
    for (int i = 0; i < n; i++) {
        if (!(cin >> x)) {
            cout << "Ошибка ввода числа!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        if (x == 100) {
            deleted++;
        } else if (x > 100) {
            numbers.push_back(x);
            if (x > largest) largest = x;
        }
    }

    ofstream temp("Temp.dat");
    if (!temp) {
        cout << "Не удалось создать Temp.dat!\n";
        return;
    }
    for (int i = 0; i < (int)numbers.size(); i++) {
        temp << numbers[i] << '\n';
    }
    temp.close();

    vector<int> slots(largest - 100 + 1, 0);
    ifstream source("Temp.dat");
    int repeats = 0;

    while (source >> x) {
        int address = x - 100;
        if (slots[address] == 0) slots[address] = x;
        else repeats++;
    }
    source.close();

    ofstream file("Num.dat");
    if (!file) {
        cout << "Не удалось создать Num.dat!\n";
        return;
    }

    for (int address = 1; address < (int)slots.size(); address++) {
        file << slots[address] << '\n';
    }
    file.close();

    cout << "Файлы Temp.dat и Num.dat созданы.\n";
    cout << "Удалено чисел, равных 100: " << deleted << '\n';
    cout << "Повторов одного адреса: " << repeats << '\n';
}

void showFile() {
    ifstream file("Num.dat");
    if (!file) {
        cout << "Файл Num.dat ещё не создан!\n";
        return;
    }

    cout << "\nNum.dat (пустые позиции обозначены [ ]):\n";
    int address = 1;
    int number;
    int count = 0;

    while (file >> number) {
        if (number == 0) {
            cout << "Запись " << address << ": [ ]\n";
        } else {
            cout << "Запись " << address << ": " << number << '\n';
            count++;
        }
        address++;
    }

    cout << "Всего различных чисел: " << count << '\n';
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int choice;
    do {
        cout << "\n===== СОРТИРОВКА В ФАЙЛЕ =====\n";
        cout << "1. Ввести числа и записать в файл\n";
        cout << "2. Просмотреть Num.dat\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) break;

        switch (choice) {
            case 1: createFile(); break;
            case 2: showFile(); break;
            case 0: cout << "Выход.\n"; break;
            default: cout << "Неверный пункт меню!\n";
        }
    } while (choice != 0);

    return 0;
}
