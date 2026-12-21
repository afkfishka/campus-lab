import os

folder = input("Введите путь к папке (Enter — папка программы): ").strip()
if folder == "":
    folder = os.path.dirname(os.path.abspath(__file__))

if os.path.isdir(folder):
    count = 0
    for name in os.listdir(folder):
        path = os.path.join(folder, name)
        if os.path.isfile(path):
            count += 1
    print("Количество файлов в папке:", count)
else:
    print("Папка не найдена.")

file_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "students.txt")
students = []

with open(file_path, "r", encoding="utf-8") as file:
    for line in file:
        data = line.strip().split(";")
        if len(data) == 4 and data[0].isdigit():
            students.append([int(data[0]), data[1], int(data[2]), data[3]])

print("\nСписок списков из файла:")
print(students)

students.sort(key=lambda student: student[2])
print("\nСтуденты по возрасту:")
for student in students:
    print(student[0], student[1], student[2], student[3], sep=";")

for student in students:
    student[2] -= 1

print("\nВозраст каждого студента уменьшен на 1:")
for student in students:
    print(student[0], student[1], student[2], student[3], sep=";")

answer = input("\nСохранить изменения в students.txt? (да/нет): ").strip().lower()
if answer in ("да", "yes", "y", "1"):
    with open(file_path, "w", encoding="utf-8") as file:
        file.write("№;ФИО;Возраст;Группа\n")
        for student in students:
            file.write(str(student[0]) + ";" + student[1] + ";" +
                       str(student[2]) + ";" + student[3] + "\n")
    print("Изменения сохранены.")
else:
    print("Изменения не сохранены.")
