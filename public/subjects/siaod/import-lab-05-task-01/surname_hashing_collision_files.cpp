#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <windows.h>
using namespace std;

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

int letter(wchar_t c) {
    size_t i = upper.find(c);
    if (i == wstring::npos) i = lower.find(c);
    if (i == wstring::npos) return 0;
    return i + 1;
}

int hashFunc(string s) {
    wstring w = decode(s);
    if (w.empty()) return 0;
    size_t i = upper.find(w[0]);
    if (i == wstring::npos) return 0;
    for (size_t j = 1; j < w.size(); j++)
        if (letter(w[j]) == 0) return 0;
    return i + 1;
}

void readHeader(string header[]) {
    ifstream f("header.txt");
    for (int i = 1; i <= 33; i++) getline(f, header[i]);
}

void add() {
    string surname, header[34];
    cout << "Введите фамилию: ";
    cin >> surname;
    int h = hashFunc(surname);
    if (h == 0) {
        cout << "Введите русскую фамилию с заглавной буквы.\n";
        return;
    }
    readHeader(header);
    if (header[h].empty()) {
        header[h] = surname;
        ofstream f("header.txt");
        for (int i = 1; i <= 33; i++) f << header[i] << '\n';
        f.close();
        if (!f) { cout << "Ошибка записи.\n"; return; }
        cout << "Адрес " << h << ": запись в header.txt.\n";
    } else {
        ofstream f(to_string(h) + ".txt", ios::app);
        f << surname << '\n';
        f.close();
        if (!f) { cout << "Ошибка записи.\n"; return; }
        cout << "Коллизия по адресу " << h << ": запись в " << h << ".txt.\n";
    }
}

bool lessSurname(string a, string b) {
    wstring x = decode(a), y = decode(b);
    for (size_t i = 0; i < x.size() && i < y.size(); i++) {
        if (letter(x[i]) != letter(y[i]))
            return letter(x[i]) < letter(y[i]);
    }
    return x.size() < y.size();
}

void show() {
    string header[34], s;
    vector<string> names;
    int used = 0, collisions = 0;
    readHeader(header);
    for (int i = 1; i <= 33; i++) {
        if (!header[i].empty()) {
            names.push_back(header[i]);
            used++;
        }
        ifstream f(to_string(i) + ".txt");
        while (getline(f, s)) {
            if (!s.empty()) {
                names.push_back(s);
                collisions++;
            }
        }
    }
    sort(names.begin(), names.end(), lessSurname);
    for (size_t i = 0; i < names.size(); i++) cout << names[i] << '\n';
    cout << "Всего фамилий: " << names.size() << '\n';
    cout << "Занято адресов: " << used << " из 33\n";
    cout << "Коллизий: " << collisions << '\n';
    if (!names.empty())
        cout << "Доля коллизий: " << 100.0 * collisions / names.size() << "%\n";
    cout << "Хеш зависит только от первой буквы, поэтому фамилии с одинаковой "
         << "первой буквой всегда дают коллизию.\n";
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    string choice;
    while (true) {
        cout << "\n1. Добавить\n2. Просмотр\n0. Выход\nВыберите действие: ";
        if (!(cin >> choice) || choice == "0") break;
        if (choice == "1") add();
        else if (choice == "2") show();
        else cout << "Неверный выбор!\n";
    }
    return 0;
}
