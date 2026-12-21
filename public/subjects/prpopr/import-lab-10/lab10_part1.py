import tkinter as tk
import random
import math
import sys
import matplotlib.pyplot as plt

root = tk.Tk()
root.title("Графика в Python")
canvas = tk.Canvas(root, width=700, height=400, bg="white")
canvas.pack()
circle = None
speed = 4

def start():
    global circle, speed
    speed = 4
    canvas.delete("all")
    circle = canvas.create_oval(30, 30, 90, 90, fill="red")
    canvas.create_line(150, 100, 300, 160, fill="blue", width=4)
    canvas.create_rectangle(350, 60, 430, 140, fill="green")

def animate():
    global speed
    if circle is not None:
        x1, y1, x2, y2 = canvas.coords(circle)
        if x2 >= 700 and speed > 0 or x1 <= 0 and speed < 0:
            speed = -speed
        canvas.move(circle, speed, 0)
    root.after(30, animate)

def random_shape():
    try:
        size = int(size_entry.get())
        if not 10 <= size <= 180:
            return
        color = color_entry.get()
        root.winfo_rgb(color)
    except (ValueError, tk.TclError):
        return
    x = random.randint(10, 680 - size)
    y = random.randint(180, 390 - size)
    shape = random.choice(["line", "square", "triangle"])
    if shape == "line":
        canvas.create_line(x, y, x + size, y + size, fill=color, width=4)
    elif shape == "square":
        canvas.create_rectangle(x, y, x + size, y + size, fill=color)
    else:
        canvas.create_polygon(x, y + size, x + size / 2, y, x + size, y + size, fill=color)

def resize(event):
    items = canvas.find_overlapping(event.x - 3, event.y - 3, event.x + 3, event.y + 3)
    if items:
        item = items[-1]
        x1, y1, x2, y2 = canvas.bbox(item)
        if (x2 - x1) * 1.1 <= 700 and (y2 - y1) * 1.1 <= 400:
            canvas.scale(item, (x1 + x2) / 2, (y1 + y2) / 2, 1.1, 1.1)

def graphs():
    x = [i / 10 for i in range(-60, 61)]
    plt.figure("Графики функций")
    plt.clf()
    plt.plot(x, [math.sin(t) for t in x], label="sin(x)")
    plt.plot(x, [math.cos(t) for t in x], label="cos(x)")
    plt.plot(x, [t * t / 10 for t in x], label="x²/10")
    plt.xlabel("x")
    plt.ylabel("y")
    plt.grid()
    plt.legend()
    plt.show(block=False)

panel = tk.Frame(root)
panel.pack()
tk.Button(panel, text="Запуск", command=start).pack(side=tk.LEFT)
tk.Label(panel, text="Цвет").pack(side=tk.LEFT)
color_entry = tk.Entry(panel, width=10)
color_entry.insert(0, "orange")
color_entry.pack(side=tk.LEFT)
tk.Label(panel, text="Размер").pack(side=tk.LEFT)
size_entry = tk.Entry(panel, width=5)
size_entry.insert(0, "60")
size_entry.pack(side=tk.LEFT)
tk.Button(panel, text="Случайная фигура", command=random_shape).pack(side=tk.LEFT)
tk.Button(panel, text="Графики", command=graphs).pack(side=tk.LEFT)
tk.Button(panel, text="Выход", command=root.destroy).pack(side=tk.LEFT)
canvas.bind("<Button-1>", resize)
start()
animate()
if "--demo" in sys.argv:
    for i in range(5):
        random_shape()
if "--graphs" in sys.argv:
    root.after(500, graphs)
root.mainloop()
