import sqlite3
from pathlib import Path

conn = sqlite3.connect(Path(__file__).with_name("lab10.db"))
cursor = conn.cursor()
cursor.execute("CREATE TABLE IF NOT EXISTS employees (employee_id INTEGER PRIMARY KEY, first_name TEXT, last_name TEXT, salary REAL)")
cursor.execute("DELETE FROM employees")
cursor.executemany("INSERT INTO employees VALUES (?, ?, ?, ?)", [(1, "Иван", "Петров", 45000), (2, "Анна", "Смирнова", 55000), (3, "Олег", "Сидоров", 65000)])

def show(title, query, params=()):
    print("\n" + title)
    cursor.execute(query, params)
    for row in cursor.fetchall():
        print(*row, sep=" | ")

show("Все сотрудники", "SELECT * FROM employees")
cursor.execute(
    "UPDATE employees SET salary = ROUND(salary * 1.1, 2) "
    "WHERE employee_id = 2"
)
show("После повышения зарплаты на 10%", "SELECT * FROM employees")
show("Поиск по фамилии Смирнова",
     "SELECT * FROM employees WHERE last_name = ?", ("Смирнова",))
cursor.execute(
    "DELETE FROM employees WHERE salary = "
    "(SELECT MIN(salary) FROM employees)"
)
show("После удаления сотрудника с минимальной зарплатой",
     "SELECT * FROM employees")

cursor.execute("CREATE TABLE IF NOT EXISTS books (id INTEGER PRIMARY KEY, title TEXT, author TEXT, year_published INTEGER)")
cursor.execute("DELETE FROM books")
cursor.executemany("INSERT INTO books VALUES (?, ?, ?, ?)", [
    (1, "Война и мир", "Лев Толстой", 1869),
    (2, "Преступление и наказание", "Фёдор Достоевский", 1866),
    (3, "Игрок", "Фёдор Достоевский", 1866),
    (4, "Мастер и Маргарита", "Михаил Булгаков", 1967),
    (5, "Анна Каренина", "Лев Толстой", 1877)
])
show("Все книги", "SELECT * FROM books")
show("Поиск по фрагменту «мир»", "SELECT * FROM books WHERE title LIKE ?", ("%мир%",))
cursor.execute("UPDATE books SET year_published = 1878 WHERE id = 5")
show("Исправленный год издания", "SELECT * FROM books WHERE id = 5")
show("Количество книг по годам", "SELECT year_published, COUNT(*) FROM books GROUP BY year_published")
conn.commit()
conn.close()
