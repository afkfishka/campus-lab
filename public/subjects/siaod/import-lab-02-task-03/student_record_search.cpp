#define NOMINMAX
#include <windows.h>
#ifdef max
#undef max
#endif
#include <iostream>
#include <string>
#include <limits>

using namespace std;

struct Person
{
    string surname;
    string birthDate;
    string address;
};

void sortRecords(Person records[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (records[j].surname > records[j + 1].surname)
            {
                Person temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}

int sequentialSearch(const Person records[], int count, const string& surname, int& steps)
{
    steps = 0;
    for (int i = 0; i < count; i++)
    {
        steps++;
        if (records[i].surname == surname)
            return i;
    }
    return -1;
}

int binarySearch(const Person records[], int count, const string& surname, int& steps)
{
    int left = 0;
    int right = count - 1;
    steps = 0;

    while (left <= right)
    {
        int middle = left + (right - left) / 2;
        steps++;
        if (records[middle].surname == surname)
            return middle;

        steps++;
        if (records[middle].surname < surname)
            left = middle + 1;
        else
            right = middle - 1;
    }

    return -1;
}

void printRecord(const Person& person)
{
    cout << "Фамилия: " << person.surname << endl;
    cout << "Дата рождения: " << person.birthDate << endl;
    cout << "Адрес: " << person.address << endl;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    const int MAX_COUNT = 100;
    Person records[MAX_COUNT];
    int count;

    cout << "Количество записей (1-100): ";
    if (!(cin >> count) || count < 1 || count > MAX_COUNT)
    {
        cout << "Некорректное количество записей." << endl;
        return 1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < count; i++)
    {
        cout << endl << "Запись " << i + 1 << endl;
        cout << "Фамилия: ";
        getline(cin, records[i].surname);
        cout << "Дата рождения: ";
        getline(cin, records[i].birthDate);
        cout << "Адрес: ";
        getline(cin, records[i].address);

        if (records[i].surname.empty())
        {
            cout << "Фамилия не может быть пустой." << endl;
            return 1;
        }
    }

    sortRecords(records, count);

    cout << endl << "Отсортированные записи:" << endl;
    for (int i = 0; i < count; i++)
    {
        cout << endl << "Запись " << i + 1 << endl;
        printRecord(records[i]);
    }

    string surname;
    cout << endl << "Введите фамилию для поиска: ";
    getline(cin, surname);

    int sequentialSteps;
    int binarySteps;
    int sequentialPosition = sequentialSearch(records, count, surname, sequentialSteps);
    int binaryPosition = binarySearch(records, count, surname, binarySteps);

    cout << endl << "Последовательный поиск:" << endl;
    if (sequentialPosition == -1)
        cout << "Запись не найдена." << endl;
    else
        printRecord(records[sequentialPosition]);
    cout << "Шагов: " << sequentialSteps << endl;

    cout << endl << "Бинарный поиск:" << endl;
    if (binaryPosition == -1)
        cout << "Запись не найдена." << endl;
    else
        printRecord(records[binaryPosition]);
    cout << "Шагов: " << binarySteps << endl;

    return 0;
}
