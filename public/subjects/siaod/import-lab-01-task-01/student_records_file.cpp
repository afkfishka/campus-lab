#define NOMINMAX
#include <windows.h>
#ifdef max
#undef max
#endif
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Student
{
    string fullName;
    string birthDate;
    unsigned char course;
    unsigned char group;
};

bool loadStudents(vector<Student>& students)
{
    ifstream file("students.txt");
    if (!file)
        return true;

    string line;
    while (getline(file, line))
    {
        stringstream row(line);
        Student student;
        string courseText;
        string groupText;
        int course;
        int group;

        if (!getline(row, student.fullName, '|'))
            continue;
        if (!getline(row, student.birthDate, '|'))
            continue;
        if (!getline(row, courseText, '|'))
            continue;
        if (!getline(row, groupText))
            continue;

        stringstream courseInput(courseText);
        stringstream groupInput(groupText);
        if (!(courseInput >> course) || !(groupInput >> group))
            continue;
        if (course < 0 || course > 255 || group < 0 || group > 255)
            continue;

        student.course = static_cast<unsigned char>(course);
        student.group = static_cast<unsigned char>(group);
        students.push_back(student);
    }

    return true;
}

bool saveStudents(const vector<Student>& students)
{
    ofstream file("students.txt");
    if (!file)
        return false;

    for (int i = 0; i < static_cast<int>(students.size()); i++)
    {
        file << students[i].fullName << '|'
             << students[i].birthDate << '|'
             << static_cast<int>(students[i].course) << '|'
             << static_cast<int>(students[i].group) << '\n';
    }

    return true;
}

void printStudent(const Student& student)
{
    cout << "ФИО: " << student.fullName << endl;
    cout << "Дата рождения: " << student.birthDate << endl;
    cout << "Курс: " << static_cast<int>(student.course) << endl;
    cout << "Группа: " << static_cast<int>(student.group) << endl;
}

void addStudent(vector<Student>& students)
{
    Student student;
    int course;
    int group;

    cout << "ФИО: ";
    getline(cin, student.fullName);
    cout << "Дата рождения: ";
    getline(cin, student.birthDate);

    if (student.fullName.empty() || student.birthDate.empty() ||
        student.fullName.find('|') != string::npos ||
        student.birthDate.find('|') != string::npos)
    {
        cout << "Некорректные данные." << endl;
        return;
    }

    cout << "Курс (0-255): ";
    if (!(cin >> course))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Некорректный курс." << endl;
        return;
    }

    cout << "Группа (0-255): ";
    if (!(cin >> group))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Некорректная группа." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (course < 0 || course > 255 || group < 0 || group > 255)
    {
        cout << "Курс и группа должны быть от 0 до 255." << endl;
        return;
    }

    student.course = static_cast<unsigned char>(course);
    student.group = static_cast<unsigned char>(group);
    students.push_back(student);

    if (saveStudents(students))
        cout << "Запись добавлена." << endl;
    else
        cout << "Не удалось сохранить файл." << endl;
}

void deleteStudent(vector<Student>& students)
{
    string fullName;
    cout << "Введите ФИО для удаления: ";
    getline(cin, fullName);

    for (int i = 0; i < static_cast<int>(students.size()); i++)
    {
        if (students[i].fullName == fullName)
        {
            students.erase(students.begin() + i);
            if (saveStudents(students))
                cout << "Запись удалена." << endl;
            else
                cout << "Не удалось сохранить файл." << endl;
            return;
        }
    }

    cout << "Запись не найдена." << endl;
}

void findStudent(const vector<Student>& students)
{
    string fullName;
    cout << "Введите ФИО для поиска: ";
    getline(cin, fullName);

    for (int i = 0; i < static_cast<int>(students.size()); i++)
    {
        if (students[i].fullName == fullName)
        {
            printStudent(students[i]);
            return;
        }
    }

    cout << "Запись не найдена." << endl;
}

void showStudents(const vector<Student>& students)
{
    if (students.empty())
    {
        cout << "Файл пуст." << endl;
        return;
    }

    for (int i = 0; i < static_cast<int>(students.size()); i++)
    {
        cout << endl << "Запись " << i + 1 << endl;
        printStudent(students[i]);
    }
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    vector<Student> students;
    loadStudents(students);

    int choice = -1;
    while (choice != 0)
    {
        cout << endl;
        cout << "1. Добавить студента" << endl;
        cout << "2. Удалить студента" << endl;
        cout << "3. Найти студента" << endl;
        cout << "4. Показать все записи" << endl;
        cout << "0. Выход" << endl;
        cout << "Выбор: ";

        if (!(cin >> choice))
        {
            if (cin.eof())
                break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Введите номер пункта." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1)
            addStudent(students);
        else if (choice == 2)
            deleteStudent(students);
        else if (choice == 3)
            findStudent(students);
        else if (choice == 4)
            showStudents(students);
        else if (choice != 0)
            cout << "Нет такого пункта." << endl;
    }

    return 0;
}
