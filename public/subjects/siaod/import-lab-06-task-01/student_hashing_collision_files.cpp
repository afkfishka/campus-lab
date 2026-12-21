#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#define NOMINMAX
#include <windows.h>
#include <clocale>

using namespace std;

struct Student {
    string fio;
    int kurs;
    int group;
};

const string upper[33] = {
    "А", "Б", "В", "Г", "Д", "Е", "Ё", "Ж", "З", "И", "Й",
    "К", "Л", "М", "Н", "О", "П", "Р", "С", "Т", "У", "Ф",
    "Х", "Ц", "Ч", "Ш", "Щ", "Ъ", "Ы", "Ь", "Э", "Ю", "Я"
};

const string lower[33] = {
    "а", "б", "в", "г", "д", "е", "ё", "ж", "з", "и", "й",
    "к", "л", "м", "н", "о", "п", "р", "с", "т", "у", "ф",
    "х", "ц", "ч", "ш", "щ", "ъ", "ы", "ь", "э", "ю", "я"
};

int letterNumber(string s, int position) {
    int index = 0;

    for (int i = 0; i < position; i++) {
        if (index >= (int)s.size()) return 0;
        unsigned char c = s[index];
        if (c >= 192) index += 2;
        else index++;
    }

    if (index >= (int)s.size()) return 0;

    unsigned char c = s[index];
    string letter;
    if (c >= 192) letter = s.substr(index, 2);
    else letter = s.substr(index, 1);

    for (int i = 0; i < 33; i++) {
        if (letter == upper[i] || letter == lower[i]) return i + 1;
    }

    return 0;
}

int hashFio(string fio) {
    int a = letterNumber(fio, 0);
    int b = letterNumber(fio, 1);
    int c = letterNumber(fio, 2);
    if (a == 0 || b == 0 || c == 0) return 0;
    return a + b + c;
}

int countLetters(string s) {
    int n = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (((unsigned char)s[i] & 192) != 128) n++;
    }
    return n;
}

bool readMain(ifstream& file, int& address, Student& s) {
    if (!(file >> address >> s.kurs >> s.group)) return false;
    file.ignore(numeric_limits<streamsize>::max(), '\n');
    return (bool)getline(file, s.fio);
}

bool readExtra(ifstream& file, Student& s) {
    if (!(file >> s.kurs >> s.group)) return false;
    file.ignore(numeric_limits<streamsize>::max(), '\n');
    return (bool)getline(file, s.fio);
}

bool isOccupied(int address) {
    ifstream file("main.dat");
    Student s;
    int h;

    while (readMain(file, h, s)) {
        if (h == address) return true;
    }
    return false;
}

bool isInLog(string filename) {
    ifstream log("log.txt");
    string line;
    while (getline(log, line)) {
        if (line == filename) return true;
    }
    return false;
}

void printStudent(Student s, int address) {
    cout << "Адрес " << address << ": " << s.fio
         << ", курс " << s.kurs << ", группа " << s.group << endl;
}

void add() {
    Student s;

    cout << "Введите ФИО (до 20 символов): ";
    getline(cin, s.fio);

    if (countLetters(s.fio) > 20 || hashFio(s.fio) == 0) {
        cout << "Введите ФИО длиной до 20 символов, начинающееся с трёх русских букв.\n";
        return;
    }

    cout << "Введите курс (0-255): ";
    if (!(cin >> s.kurs)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Неверный курс!\n";
        return;
    }

    cout << "Введите группу (0-255): ";
    if (!(cin >> s.group)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Неверная группа!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (s.kurs < 0 || s.kurs > 255 || s.group < 0 || s.group > 255) {
        cout << "Курс и группа должны быть в пределах 0-255.\n";
        return;
    }

    int h = hashFio(s.fio);
    if (!isOccupied(h)) {
        ofstream file("main.dat", ios::app);
        if (!file) {
            cout << "Ошибка открытия main.dat!\n";
            return;
        }
        file << h << " " << s.kurs << " " << s.group << "\n" << s.fio << "\n";
        cout << "Запись добавлена в main.dat, адрес " << h << endl;
    } else {
        string filename = to_string(h) + ".dat";
        bool listed = isInLog(filename);
        ifstream check(filename);
        bool exists = check.good();
        check.close();

        ofstream file;
        if (listed || exists) file.open(filename, ios::app);
        else file.open(filename);
        if (!file) {
            cout << "Ошибка открытия " << filename << "!\n";
            return;
        }
        file << s.kurs << " " << s.group << "\n" << s.fio << "\n";
        file.close();

        if (!listed) {
            ofstream log("log.txt", ios::app);
            log << filename << "\n";
        }
        cout << "Коллизия! Запись добавлена в " << filename << endl;
    }
}

void search() {
    string fio;
    cout << "Введите ФИО для поиска: ";
    getline(cin, fio);

    int h = hashFio(fio);
    if (h == 0) {
        cout << "Первые три символа ФИО должны быть русскими буквами.\n";
        return;
    }

    int found = 0;
    ifstream mainFile("main.dat");
    Student s;
    int address;
    while (readMain(mainFile, address, s)) {
        if (address == h && s.fio == fio) {
            printStudent(s, address);
            found++;
        }
    }

    ifstream extra(to_string(h) + ".dat");
    while (readExtra(extra, s)) {
        if (s.fio == fio) {
            printStudent(s, h);
            found++;
        }
    }

    if (found == 0) cout << "Запись не найдена.\n";
    else cout << "Найдено записей: " << found << endl;
}

void show() {
    int count = 0;
    Student s;
    int address;
    ifstream mainFile("main.dat");

    cout << "\nОсновной файл main.dat:\n";
    while (readMain(mainFile, address, s)) {
        printStudent(s, address);
        count++;
    }

    ifstream log("log.txt");
    string filename;
    while (getline(log, filename)) {
        ifstream extra(filename);
        if (!extra) continue;

        cout << "\nВспомогательный файл " << filename << ":\n";
        while (readExtra(extra, s)) {
            cout << s.fio << ", курс " << s.kurs
                 << ", группа " << s.group << endl;
            count++;
        }
    }

    if (count == 0) cout << "Записей пока нет.\n";
    else cout << "\nВсего записей: " << count << endl;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");

    int choice;
    do {
        cout << "\n===== ХЕШИРОВАНИЕ СТУДЕНТОВ =====\n";
        cout << "1. Добавить запись\n";
        cout << "2. Найти запись по ФИО\n";
        cout << "3. Показать все записи\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Неверный пункт меню!\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: add(); break;
            case 2: search(); break;
            case 3: show(); break;
            case 0: cout << "Выход из программы.\n"; break;
            default: cout << "Неверный пункт меню!\n";
        }
    } while (choice != 0);

    return 0;
}
