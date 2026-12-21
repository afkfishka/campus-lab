import os
import random
import sqlite3
import tkinter as tk


folder = os.path.dirname(os.path.abspath(__file__))
connection = sqlite3.connect(os.path.join(folder, "lab10_game.db"))
cursor = connection.cursor()
cursor.execute("CREATE TABLE IF NOT EXISTS items (id INTEGER PRIMARY KEY, name TEXT, points INTEGER, weight INTEGER, color TEXT)")
cursor.execute("CREATE TABLE IF NOT EXISTS scores (id INTEGER PRIMARY KEY AUTOINCREMENT, score INTEGER)")

if cursor.execute("SELECT COUNT(*) FROM items").fetchone()[0] == 0:
    cursor.executemany("INSERT INTO items VALUES (?, ?, ?, ?, ?)", [
        (1, "Яблоко", 10, 6, "red"),
        (2, "Звезда", 30, 2, "gold"),
        (3, "Монета", 20, 4, "orange"),
        (4, "Бомба", -25, 1, "gray25")
    ])
    connection.commit()


class SimpleAI:
    def __init__(self):
        rows = cursor.execute("SELECT score FROM scores ORDER BY id DESC LIMIT 10").fetchall()
        self.speed = 3.5
        if rows:
            average = sum(row[0] for row in rows) / len(rows)
            if average > 150:
                self.speed = 5
            elif average < 50:
                self.speed = 2.8

    def choose_item(self, items):
        weights = [item[3] for item in items]
        return random.choices(items, weights=weights, k=1)[0]


class CatchGame:
    def __init__(self):
        self.root = tk.Tk()
        self.root.title("Ловец — лабораторная работа №10")
        self.root.resizable(False, False)
        self.root.geometry("700x570")
        self.canvas = tk.Canvas(self.root, width=680, height=490, bg="alice blue")
        self.canvas.pack(padx=10, pady=10)
        self.label = tk.Label(self.root, font=("Arial", 12))
        self.label.pack()
        self.buttons = tk.Frame(self.root)
        self.buttons.pack()
        tk.Button(self.buttons, text="Начать заново", command=self.restart).pack(side="left", padx=8)
        tk.Button(self.buttons, text="Выход", command=self.close).pack(side="left", padx=8)

        self.items = cursor.execute("SELECT * FROM items").fetchall()
        self.root.bind("<Left>", self.move_left)
        self.root.bind("<Right>", self.move_right)
        self.root.bind("<a>", self.move_left)
        self.root.bind("<d>", self.move_right)
        self.root.protocol("WM_DELETE_WINDOW", self.close)
        self.restart()
        self.root.mainloop()

    def restart(self):
        self.game_id = getattr(self, "game_id", 0) + 1
        self.ai = SimpleAI()
        self.score = 0
        self.misses = 0
        self.caught = 0
        self.active = True
        self.objects = []
        self.basket_x = 340
        self.counter = 0
        self.canvas.delete("all")
        self.basket = self.canvas.create_rectangle(290, 455, 390, 475, fill="saddlebrown", outline="black")
        self.update_label()
        self.canvas.focus_set()
        self.tick(self.game_id)

    def move_left(self, event):
        if self.active:
            self.basket_x = max(50, self.basket_x - 30)
            self.canvas.coords(self.basket, self.basket_x - 50, 455, self.basket_x + 50, 475)

    def move_right(self, event):
        if self.active:
            self.basket_x = min(630, self.basket_x + 30)
            self.canvas.coords(self.basket, self.basket_x - 50, 455, self.basket_x + 50, 475)

    def update_label(self):
        self.label.config(text="Очки: " + str(self.score) + "     Поймано: " +
                          str(self.caught) + "     Промахи: " + str(self.misses) +
                          "/10     Скорость: " + str(round(self.ai.speed, 1)))

    def tick(self, game_id):
        if not self.active or game_id != self.game_id:
            return
        self.counter += 1

        if self.counter % 35 == 0:
            item = self.ai.choose_item(self.items)
            x = random.randint(25, 655)
            oval = self.canvas.create_oval(x - 12, -25, x + 12, -1,
                                           fill=item[4], outline="black")
            self.objects.append([oval, x, item[2], item[1]])

        for obj in self.objects[:]:
            self.canvas.move(obj[0], 0, self.ai.speed)
            x1, y1, x2, y2 = self.canvas.coords(obj[0])
            if y2 >= 455:
                if abs(obj[1] - self.basket_x) <= 55:
                    self.score += obj[2]
                    self.caught += 1
                    if self.caught % 5 == 0:
                        self.ai.speed = min(12, self.ai.speed + 0.5)
                elif obj[2] > 0:
                    self.misses += 1
                self.canvas.delete(obj[0])
                self.objects.remove(obj)
                self.update_label()

        if self.misses >= 10:
            self.active = False
            cursor.execute("INSERT INTO scores(score) VALUES (?)", (self.score,))
            connection.commit()
            best = cursor.execute("SELECT MAX(score) FROM scores").fetchone()[0]
            self.canvas.create_text(340, 230, text="Игра окончена!", font=("Arial", 25, "bold"), fill="darkred")
            self.canvas.create_text(340, 270, text="Счёт: " + str(self.score) + "   Рекорд: " + str(best),
                                    font=("Arial", 17), fill="black")
            return

        self.root.after(30, lambda: self.tick(game_id))

    def close(self):
        self.active = False
        self.root.destroy()
        connection.close()


CatchGame()
