import subprocess, time
import matplotlib.pyplot as plt

# Список тестовых файлов и набор используемых потоков
FILES   = ["test_100.txt", "test_1000.txt", "test_10000.txt", "test_100000.txt", "test_1000000.txt", "test_10000000.txt"]
THREADS = [1, 2, 4, 8, 16]
RUNS = 5   # число запусков для каждого замера (берётся минимум)

results = {}   # словарь (N, threads) 

# Основной цикл замеров: по файлам и по числу потоков
for path in FILES:
    N = int(open(path).readline())   # первая строка файла — количество точек
    for th in THREADS:
        times = []
        for i in range (RUNS):
            # Запуск программы ./hull с числом потоков th, вход — тестовый файл
            r = subprocess.run(["./hull", str(th), "quiet"], stdin=open(path), capture_output=True, text=True)
            t = None
            # Извлекаем строку "TIME <секунды>" из вывода
            for line in r.stdout.splitlines():
                if line.startswith("TIME "):
                    times.append(float(line.split()[1]))
                    break
        t = min(times)
        results[(N, th)] = t
        print(f"N={N:>6} th={th:>2} t={t:.6f}")

# Уникальные значения N (по возрастанию) для построения графиков
Ns = sorted({N for N, _ in results})

# График 1: зависимость времени от числа потоков
plt.figure()
for N in Ns:
    xs = [th for th in THREADS]
    ys = [results[(N, th)] for th in xs]
    plt.plot(xs, ys, "-o", label=f"N={N}")
plt.xlabel("threads"); plt.ylabel("time (s)")
plt.title("Time"); plt.legend(); plt.grid(True)
plt.yscale("log")
plt.show()

# График 2: ускорение (speedup) = время в 1 поток / время в th потоков
plt.figure()
for N in Ns:
    t1 = results[(N, 1)]
    xs = [th for th in THREADS]
    ys = [t1 / results[(N, th)] for th in xs]
    plt.plot(xs, ys, "-o", label=f"N={N}")
plt.plot(THREADS, THREADS, "--", color="gray") # идеальное ускорение y=x
plt.xlabel("threads"); plt.ylabel("speedup")
plt.title("Speedup"); plt.legend(); plt.grid(True)
plt.show()

# График 3: эффективность = ускорение / число потоков (1.0 — идеал)
plt.figure()
for N in Ns:
    t1 = results[(N, 1)]
    xs = [th for th in THREADS]
    ys = [t1 / (th * results[(N, th)]) for th in xs]
    plt.plot(xs, ys, "-o", label=f"N={N}")
plt.axhline(1.0, ls="--", color="gray")  # идеальная эффективность = 1
plt.xlabel("threads"); plt.ylabel("efficiency")
plt.title("Efficiency"); plt.legend(); plt.grid(True)
plt.show()