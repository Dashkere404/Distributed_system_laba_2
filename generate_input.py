import random

# Генерирует файл с n_points уникальными случайными точками в диапазоне [lo, hi]
def generate_unique(filename, n_points, lo=-100.0, hi=100.0):
    seen = set() # множество уже сгенерированных точек для контроля уникальности
    pts = []
    while len(pts) < n_points:
        x = round(random.uniform(lo, hi), 6)
        y = round(random.uniform(lo, hi), 6)
        if (x, y) not in seen:
            seen.add((x, y))
            pts.append((x, y))
    # Записываем в файл: первая строка — количество, далее по строке на точку
    with open(filename, 'w') as f:
        f.write(f"{n_points}\n")
        for x, y in pts:
            f.write(f"{x:.6f} {y:.6f}\n")

if __name__ == "__main__":
    # Список размеров задач для тестов
    test_sizes = [100, 1000, 10000, 100000, 1000000, 10000000]
    
    # Для каждого размера создаём файл test_<n>.txt
    for n in test_sizes:
        filename = f"test_{n}.txt"
        generate_unique(filename, n)