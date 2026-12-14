"""
Графическое отделение корня уравнения sqrt(x) - cos(0.387 x) = 0.
Автор: Иноземцев Илья.

Строит график f(x) на [0; 2], ищет отрезок, где f меняет знак,
и сохраняет картинку graph.png.
Запуск: python graph.py
"""
import math

import matplotlib.pyplot as plt


def f(x):
    return math.sqrt(x) - math.cos(0.387 * x)


def sign_changes(start, end, step):
    """Делит [start; end] на куски длины step и возвращает те, где f меняет знак."""
    result = []
    n = int((end - start) / step)        # сколько кусков
    for i in range(n):
        left = start + i * step
        right = left + step
        if f(left) * f(right) <= 0:
            result.append((left, right))
    return result


def main():
    start, end, step = 0, 2, 0.2

    segments = sign_changes(start, end, step)
    print("Отрезки, где f меняет знак:", segments)
    a, b = segments[0]
    print("f(a) =", f(a), "при a =", a)
    print("f(b) =", f(b), "при b =", b)

    # 201 точка от start до end
    xs = [start + (end - start) * i / 200 for i in range(201)]
    ys = [f(x) for x in xs]

    plt.figure(figsize=(9, 5.5))
    plt.plot(xs, ys, label="f(x) = √x - cos(0.387x)")
    plt.axhline(0, color="black")                  # ось x
    plt.axvline(a, color="red", linestyle="--")    # левый конец отрезка
    plt.axvline(b, color="red", linestyle="--")    # правый конец отрезка
    plt.title("Корень лежит на отрезке [" + str(a) + "; " + str(b) + "]")
    plt.xlabel("x")
    plt.ylabel("f(x)")
    plt.grid()
    plt.legend()
    plt.savefig("graph.png", dpi=150)
    print("График сохранён в graph.png")


main()
