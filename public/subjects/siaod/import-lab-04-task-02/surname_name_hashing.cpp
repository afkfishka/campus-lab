#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#define NOMINMAX
#include <windows.h>

using namespace std;

struct Student {
    string surname;
    string name;
    int address;
};

const wstring upper = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
const wstring lower = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя";

wstring decode(string s) {
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.c_str(), -1, NULL, 0);
    if (n == 0) return L"";

    wstring result(n, L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.c_str(), -1, &result[0], n);
    result.resize(n - 1);
    return result;
}

int letterNumber(wchar_t c) {
    size_t i = upper.find(c);
    if (i == wstring::npos) i = lower.find(c);
    if (i == wstring::npos) return 0;
    return (int)i + 1;
}

int hashFunc(string surname) {
    wstring s = decode(surname);
    if (s.size() < 2) return 0;
    int a = letterNumber(s[0]);
    int b = letterNumber(s[1]);
    if (a == 0 || b == 0) return 0;
    return 33 * (a - 1) + b;
}

bool validSurname(string surname) {
    wstring s = decode(surname);
    if (s.size() < 2) return false;
    if (upper.find(s[0]) == wstring::npos) return false;

    for (size_t i = 1; i < s.size(); i++) {
        if (letterNumber(s[i]) == 0) return false;
    }
    return true;
}

bool russianLess(string a, string b) {
    wstring x = decode(a);
    wstring y = decode(b);

    for (size_t i = 0; i < x.size() && i < y.size(); i++) {
        int c1 = letterNumber(x[i]);
        int c2 = letterNumber(y[i]);
        if (c1 != c2) return c1 < c2;
    }
    return x.size() < y.size();
}

bool studentLess(Student a, Student b) {
    if (a.address != b.address) return a.address < b.address;
    if (a.surname != b.surname) return russianLess(a.surname, b.surname);
    return russianLess(a.name, b.name);
}

vector<Student> readStudents() {
    vector<Student> students;
    ifstream file("Students.txt");
    Student s;

    while (file >> s.address >> s.surname >> s.name) {
        students.push_back(s);
    }
    return students;
}

void add() {
    Student s;

    cout << "Введите фамилию: ";
    cin >> s.surname;
    cout << "Введите имя: ";
    cin >> s.name;

    if (!validSurname(s.surname)) {
        cout << "Фамилия должна начинаться с заглавной русской буквы и иметь длину от 2.\n";
        return;
    }

    s.address = hashFunc(s.surname);
    vector<Student> students = readStudents();

    int collisions = 0;
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].address == s.address) collisions++;
    }

    students.push_back(s);
    sort(students.begin(), students.end(), studentLess);

    ofstream file("Students.txt");
    if (!file) {
        cout << "Не удалось открыть Students.txt!\n";
        return;
    }

    for (size_t i = 0; i < students.size(); i++) {
        file << students[i].address << " " << students[i].surname
             << " " << students[i].name << '\n';
    }
    file.close();

    cout << "Запись добавлена. Адрес: " << s.address << endl;
    if (collisions > 0) cout << "Совпадений хеша: " << collisions << endl;
}

void show() {
    vector<Student> students = readStudents();
    sort(students.begin(), students.end(), studentLess);

    if (students.empty()) {
        cout << "Записей пока нет.\n";
        return;
    }

    cout << "\nАдрес | Фамилия Имя\n";
    for (size_t i = 0; i < students.size(); i++) {
        cout << students[i].address << " | " << students[i].surname
             << " " << students[i].name << endl;
    }
    cout << "Всего: " << students.size() << endl;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int choice;
    do {
        cout << "\n===== ХЕШИРОВАНИЕ ПО ФАМИЛИИ =====\n";
        cout << "1. Добавить запись\n";
        cout << "2. Посмотреть записи по порядку\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) break;

        switch (choice) {
            case 1: add(); break;
            case 2: show(); break;
            case 0: cout << "Выход.\n"; break;
            default: cout << "Неверный пункт меню!\n";
        }
    } while (choice != 0);

    return 0;
}
