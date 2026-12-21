#define NOMINMAX
#include <windows.h>
#ifdef max
#undef max
#endif
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cmath>
#include <iomanip>

using namespace std;

int sequentialSearch(const vector<double>& values, double key, int& steps)
{
    steps = 0;
    for (int i = 0; i < static_cast<int>(values.size()); i++)
    {
        steps++;
        if (fabs(values[i] - key) < 0.000001)
            return i;
    }
    return -1;
}

int binarySearch(const vector<double>& values, double key, int& steps)
{
    int left = 0;
    int right = static_cast<int>(values.size()) - 1;
    steps = 0;

    while (left <= right)
    {
        int middle = left + (right - left) / 2;
        steps++;
        if (fabs(values[middle] - key) < 0.000001)
            return middle;

        steps++;
        if (values[middle] < key)
            left = middle + 1;
        else
            right = middle - 1;
    }

    return -1;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    const int SIZE = 1000;
    vector<double> values(SIZE);
    srand(static_cast<unsigned int>(time(0)));

    for (int i = 0; i < SIZE; i++)
        values[i] = (rand() % 100000) / 100.0;

    sort(values.begin(), values.end());

    ofstream file("numbers_1000.txt");
    if (!file)
    {
        cout << "Не удалось создать файл numbers_1000.txt." << endl;
        return 1;
    }

    file << fixed << setprecision(2);
    for (int i = 0; i < SIZE; i++)
        file << values[i] << endl;
    file.close();

    cout << fixed << setprecision(2);
    cout << "Создан отсортированный массив из " << SIZE << " вещественных чисел." << endl;
    cout << "Все значения сохранены в numbers_1000.txt." << endl;
    cout << "Первые 20 чисел: ";
    for (int i = 0; i < 20; i++)
        cout << values[i] << ' ';
    cout << endl;
    cout << "Последние 20 чисел: ";
    for (int i = SIZE - 20; i < SIZE; i++)
        cout << values[i] << ' ';
    cout << endl;

    double key;
    cout << "Введите число для поиска: ";
    if (!(cin >> key))
    {
        cout << "Некорректное число." << endl;
        return 1;
    }

    int sequentialSteps;
    int binarySteps;
    int sequentialPosition = sequentialSearch(values, key, sequentialSteps);
    int binaryPosition = binarySearch(values, key, binarySteps);

    if (sequentialPosition == -1)
        cout << "Последовательный поиск: элемент не найден." << endl;
    else
        cout << "Последовательный поиск: позиция " << sequentialPosition + 1 << "." << endl;
    cout << "Шагов последовательного поиска: " << sequentialSteps << endl;

    if (binaryPosition == -1)
        cout << "Бинарный поиск: элемент не найден." << endl;
    else
        cout << "Бинарный поиск: позиция " << binaryPosition + 1 << "." << endl;
    cout << "Шагов бинарного поиска: " << binarySteps << endl;

    return 0;
}
