import subprocess
import matplotlib.pyplot as plt

# Набор тестовых случаев: имя -> список точек (x, y)
CASES = {
    "1 point":       [(0, 0)],
    "2 points":      [(0, 0), (5, 5)],
    "3 collinear":   [(0, 0), (2, 2), (4, 4)],
    "3 non-collinear": [(0, 0), (4, 0), (2, 3)],
    "line + point":  [(0, 0), (1, 1), (2, 2), (3, 3), (1, 3)],
    "general":       [(0,0),(3,0),(3,3),(0,3),(1,1),(2,2),(1,2),(2,1),(0,1),(3,2)],
    "general_2": [(2,1), (3,3), (6,1), (8,3), (8,6), (6,5), (5,2), (4,4), (2,5)],
    "general_3": [(0,0), (1,9), (5,7), (2,6), (8,0), (0,3)]
}

# Сетка 4х2 для отображения всех тестовых случаев
fig, axes = plt.subplots(4, 2, figsize=(12, 10))

for ax, (name, pts) in zip(axes.flat, CASES.items()):
    # Записываем точки теста во входной файл
    with open("input.txt", "w") as f:
        f.write(f"{len(pts)}\n")
        for x, y in pts:
            f.write(f"{x} {y}\n")

    # Запускаем ./hull в 4 потока, вход — записанный файл
    r = subprocess.run(["./hull", "4"], stdin=open("input.txt"), capture_output=True, text=True)
    lines = r.stdout.strip().splitlines()
    # пропустить строки, начинающиеся с "TIME "
    lines = [l for l in lines if not l.startswith("TIME")]
    nh = int(lines[0]) # число вершин в построенной оболочке
    hull = [tuple(map(float, l.split())) for l in lines[1:1+nh]] # координаты вершин
    
    # Рисуем исходные точки серым
    xs, ys = zip(*pts)
    ax.scatter(xs, ys, s=15, c="gray")

    # Рисуем оболочку красной линией (замыкаем в кольцо)
    hx = [p[0] for p in hull] + [hull[0][0]]
    hy = [p[1] for p in hull] + [hull[0][1]]
    ax.plot(hx, hy, "-o", c="red")

    # Подписываем вершины оболочки их индексами
    for i, (x, y) in enumerate(hull):
        ax.text(x, y, str(i), fontsize=12, color="blue", ha="center", va="bottom")

    ax.set_aspect("equal")  # одинаковый масштаб по осям
    ax.set_title(f"{name}  (N={len(pts)}, hull={nh})")
    ax.grid(True, alpha=0.3)

plt.tight_layout()
plt.show()