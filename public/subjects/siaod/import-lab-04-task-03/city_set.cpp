#include <iostream>
#include <string>
#include <limits>
#define NOMINMAX
#include <windows.h>

using namespace std;

struct Node {
    string city;
    Node* next;
    Node* prev;
};

Node* head = NULL;
Node* tail = NULL;

bool contains(string city) {
    Node* p = head;
    while (p != NULL) {
        if (p->city == city) return true;
        p = p->next;
    }
    return false;
}

void add() {
    string city;
    cout << "Введите город: ";
    getline(cin, city);

    if (city.empty()) {
        cout << "Название не должно быть пустым!\n";
        return;
    }
    if (contains(city)) {
        cout << "Этот город уже есть в множестве!\n";
        return;
    }

    Node* p = new Node;
    p->city = city;
    p->next = NULL;
    p->prev = tail;

    if (tail == NULL) head = p;
    else tail->next = p;
    tail = p;

    cout << "Город добавлен!\n";
}

void removeCity() {
    string city;
    cout << "Введите город для удаления: ";
    getline(cin, city);

    Node* p = head;
    while (p != NULL && p->city != city) {
        p = p->next;
    }

    if (p == NULL) {
        cout << "Город не найден!\n";
        return;
    }

    if (p->prev == NULL) head = p->next;
    else p->prev->next = p->next;

    if (p->next == NULL) tail = p->prev;
    else p->next->prev = p->prev;

    delete p;
    cout << "Город удалён!\n";
}

void power() {
    int count = 0;
    Node* p = head;

    while (p != NULL) {
        count++;
        p = p->next;
    }

    cout << "Мощность множества: " << count << endl;
}

void show() {
    if (head == NULL) {
        cout << "Множество пустое!\n";
        return;
    }

    cout << "Города множества:\n";
    Node* p = head;
    while (p != NULL) {
        cout << p->city << endl;
        p = p->next;
    }
}

void search() {
    string city;
    cout << "Введите город для проверки: ";
    getline(cin, city);

    if (contains(city)) cout << "Город принадлежит множеству!\n";
    else cout << "Город не принадлежит множеству.\n";
}

void clear() {
    while (head != NULL) {
        Node* p = head;
        head = head->next;
        delete p;
    }
    tail = NULL;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int choice;
    do {
        cout << "\n===== МНОЖЕСТВО ГОРОДОВ =====\n";
        cout << "1. Добавить город\n";
        cout << "2. Удалить город\n";
        cout << "3. Определить мощность множества\n";
        cout << "4. Просмотреть элементы\n";
        cout << "5. Проверить принадлежность города\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: add(); break;
            case 2: removeCity(); break;
            case 3: power(); break;
            case 4: show(); break;
            case 5: search(); break;
            case 0: cout << "Выход.\n"; break;
            default: cout << "Неверный пункт меню!\n";
        }
    } while (choice != 0);

    clear();
    return 0;
}
