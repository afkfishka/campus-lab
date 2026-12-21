#include <iostream>
#include <string>
#include <limits>
#define NOMINMAX
#include <windows.h>

using namespace std;

struct Node {
    string city;
    int population;
    Node* next;
    Node* prev;
};

void add(Node*& head, Node*& tail) {
    Node* p = new Node;

    cout << "Введите название города: ";
    getline(cin, p->city);

    cout << "Введите количество населения: ";
    if (!(cin >> p->population) || p->population < 0) {
        cout << "Население должно быть неотрицательным числом!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        delete p;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    p->next = NULL;
    p->prev = NULL;

    if (head == NULL) {
        head = p;
        tail = p;
    } else {
        tail->next = p;
        p->prev = tail;
        tail = p;
    }

    cout << "Город добавлен!" << endl;
}

void showForward(Node* head) {
    if (head == NULL) {
        cout << "Список пуст!" << endl;
        return;
    }

    Node* temp = head;

    while (temp != NULL) {
        cout << "Город: " << temp->city << endl;
        cout << "Население: " << temp->population << endl;
        cout << endl;

        temp = temp->next;
    }
}

void showBackward(Node* tail) {
    if (tail == NULL) {
        cout << "Список пуст!" << endl;
        return;
    }

    Node* temp = tail;

    while (temp != NULL) {
        cout << "Город: " << temp->city << endl;
        cout << "Население: " << temp->population << endl;
        cout << endl;

        temp = temp->prev;
    }
}

void search(Node* head) {
    string city;

    cout << "Введите название города: ";
    getline(cin, city);

    Node* temp = head;

    while (temp != NULL) {
        if (temp->city == city) {
            cout << "Город найден!" << endl;
            cout << "Название: " << temp->city << endl;
            cout << "Население: " << temp->population << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "Город не найден!" << endl;
}

void deleteCity(Node*& head, Node*& tail) {
    string city;

    cout << "Введите название города для удаления: ";
    getline(cin, city);

    Node* temp = head;

    while (temp != NULL) {
        if (temp->city == city) {
            if (temp == head) {
                head = temp->next;
            } else {
                temp->prev->next = temp->next;
            }

            if (temp == tail) {
                tail = temp->prev;
            } else {
                temp->next->prev = temp->prev;
            }

            delete temp;

            cout << "Город удален!" << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "Город не найден!" << endl;
}

void clear(Node*& head) {
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Node* head = NULL;
    Node* tail = NULL;

    int choice;

    do {
        cout << endl;
        cout << "===== ДВУСВЯЗНЫЙ СПИСОК ГОРОДОВ =====" << endl;
        cout << "1. Добавить город" << endl;
        cout << "2. Удалить город" << endl;
        cout << "3. Просмотр слева направо" << endl;
        cout << "4. Просмотр справа налево" << endl;
        cout << "5. Найти город" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";

        if (!(cin >> choice)) break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                add(head, tail);
                break;

            case 2:
                deleteCity(head, tail);
                break;

            case 3:
                showForward(head);
                break;

            case 4:
                showBackward(tail);
                break;

            case 5:
                search(head);
                break;

            case 0:
                cout << "Выход из программы." << endl;
                break;

            default:
                cout << "Неверный пункт меню!" << endl;
        }

    } while (choice != 0);

    clear(head);

    return 0;
}
