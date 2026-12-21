#include <iostream>
#include <string>
#include <limits>
#define NOMINMAX
#include <windows.h>

using namespace std;

struct Node {
    string fam;
    string name;
    string otch;
    string dr;
    Node* next;
};

void add(Node*& head) {
    Node* p = new Node;

    cout << "Введите фамилию: ";
    getline(cin, p->fam);

    cout << "Введите имя: ";
    getline(cin, p->name);

    cout << "Введите отчество: ";
    getline(cin, p->otch);

    cout << "Введите дату рождения: ";
    getline(cin, p->dr);

    p->next = NULL;

    if (head == NULL) {
        head = p;
    } else {
        Node* temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = p;
    }

    cout << "Запись добавлена!" << endl;
}

void show(Node* head) {
    if (head == NULL) {
        cout << "Список пуст!" << endl;
        return;
    }

    Node* temp = head;

    while (temp != NULL) {
        cout << endl;
        cout << "Фамилия: " << temp->fam << endl;
        cout << "Имя: " << temp->name << endl;
        cout << "Отчество: " << temp->otch << endl;
        cout << "Дата рождения: " << temp->dr << endl;

        temp = temp->next;
    }
}

void search(Node* head) {
    string fam;

    cout << "Введите фамилию для поиска: ";
    getline(cin, fam);

    Node* temp = head;

    while (temp != NULL) {
        if (temp->fam == fam) {
            cout << "Запись найдена!" << endl;
            cout << "Фамилия: " << temp->fam << endl;
            cout << "Имя: " << temp->name << endl;
            cout << "Отчество: " << temp->otch << endl;
            cout << "Дата рождения: " << temp->dr << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "Запись не найдена!" << endl;
}

void remove(Node*& head) {
    string fam;

    cout << "Введите фамилию для удаления: ";
    getline(cin, fam);

    Node* temp = head;
    Node* prev = NULL;

    while (temp != NULL) {
        if (temp->fam == fam) {
            if (prev == NULL) {
                head = temp->next;
            } else {
                prev->next = temp->next;
            }

            delete temp;

            cout << "Запись удалена!" << endl;
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << "Запись не найдена!" << endl;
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

    int choice;

    do {
        cout << endl;
        cout << "===== ОДНОСВЯЗНЫЙ СПИСОК =====" << endl;
        cout << "1. Добавить запись" << endl;
        cout << "2. Удалить запись" << endl;
        cout << "3. Показать список" << endl;
        cout << "4. Найти запись" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";

        if (!(cin >> choice)) break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                add(head);
                break;

            case 2:
                remove(head);
                break;

            case 3:
                show(head);
                break;

            case 4:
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
