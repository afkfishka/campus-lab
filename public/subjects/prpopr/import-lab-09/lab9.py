import os


def count_files():
    folder = input("Введите путь к папке (Enter — папка программы): ").strip()
    if folder == "":
        folder = os.path.dirname(os.path.abspath(__file__))
    if not os.path.isdir(folder):
        print("Папка не найдена.")
        return
    count = 0
    for name in os.listdir(folder):
        if os.path.isfile(os.path.join(folder, name)):
            count += 1
    print("Количество файлов в папке:", count)


def load_students():
    students = []
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "students.txt")
    with open(path, "r", encoding="utf-8") as file:
        for line in file:
            data = line.strip().split(";")
            if len(data) == 4 and data[0].isdigit():
                students.append([int(data[0]), data[1], int(data[2]), data[3]])
    return students


def show_students(students):
    students.sort(key=lambda student: student[2])
    print("\nСтуденты по возрасту:")
    for student in students:
        print(student[0], student[1], student[2], student[3], sep=";")


def decrease_ages(students):
    for student in students:
        student[2] -= 1
    print("\nВозраст студентов уменьшен на 1:")
    for student in students:
        print(student[0], student[1], student[2], student[3], sep=";")


def save_students(students):
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "students.txt")
    with open(path, "w", encoding="utf-8") as file:
        file.write("№;ФИО;Возраст;Группа\n")
        for student in students:
            file.write(str(student[0]) + ";" + student[1] + ";" +
                       str(student[2]) + ";" + student[3] + "\n")
    print("Изменения сохранены в students.txt.")


def ask_continue():
    while True:
        answer = input("\nВы хотите продолжить? (да/нет): ").strip().lower()
        if answer in ("да", "yes", "y", "1"):
            return True
        if answer in ("нет", "no", "n", "0"):
            return False
        print("Введите да или нет.")


students = load_students()

while True:
    print("\nМЕНЮ")
    print("0 — Выход из программы")
    print("1 — Подсчёт файлов в папке")
    print("2 — Вывод студентов по возрасту")
    print("3 — Уменьшение возраста студентов на 1")
    print("4 — Сохранение изменений в файл")

    choice = input("Выберите пункт: ").strip()

    if choice == "0":
        break
    elif choice == "1":
        count_files()
    elif choice == "2":
        show_students(students)
    elif choice == "3":
        decrease_ages(students)
    elif choice == "4":
        save_students(students)
    else:
        print("Неверный пункт меню.")
        continue

    if not ask_continue():
        break

print("Программа завершена.")
