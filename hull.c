#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include "timer.h"
int CUTOFF = 1000;

// Структура одной точки
typedef struct {
    double x;
    double y;
} Point;

// Структура массива точек
typedef struct {
    Point* points;
    int n;
} Hull;

// Компаратор для qsort: сортировка точек по X, при равенстве — по Y
int compare_by_x_then_y(const void* a, const void* b) {
    const Point* pa = (const Point*)a;
    const Point* pb = (const Point*)b;
    
    if (pa->x != pb->x) 
        return (pa->x > pb->x) - (pa->x < pb->x); 
    
    return (pa->y > pb->y) - (pa->y < pb->y);     
}

// Чтение N точек из стандартного ввода в массив points
void read_points (Point* points, int N){
    for (int i = 0; i<N; i++){
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }
}

// Возвращает индекс следующей точки против часовой стрелки (по кругу)
int next_ccw (int i, int n) {return (i+1)%n;}
// Возвращает индекс предыдущей точки против часовой стрелки (по кругу)
int prev_ccw (int i, int n) {return (n+i-1)%n;}
// Векторное произведение (b-a) x (c-a): знак показывает ориентацию точек a,b,c
double vec_multi(Point a, Point b, Point c) {return (b.x - a.x)*(c.y-a.y) - (b.y-a.y)*(c.x-a.x);}

// Находит верхние касательные точки (l_top, r_top) между левой и правой оболочками
void find_upper_points(Hull L, Hull R, int* l_top, int* r_top){
    int li = 0;
    int ri = 0;
    // Инициализация: самая правая верхняя точка L и самая левая нижняя точка R
    for (int i=0; i<L.n; i++){
        if (L.points[i].x > L.points[li].x) li=i;
        else if (L.points[i].x == L.points[li].x && L.points[i].y > L.points[li].y) li=i;
    }
    for (int i=0; i<R.n; i++){
        if (R.points[i].x < R.points[ri].x) ri=i;
        else if (R.points[i].x == R.points[ri].x && R.points[i].y < R.points[ri].y) ri=i;
    }
    // Итеративно сдвигаем касательные, пока не найдём верхнюю общую касательную
    while (1){
        Point l = L.points[li], r = R.points[ri];
        Point cr = R.points[prev_ccw(ri, R.n)];
        double vm = vec_multi(l, r, cr);
        double dx = r.x - l.x, dy = r.y - l.y;
        double dr2 = dx*dx + dy*dy;
        double tr = (cr.x - l.x)*dx + (cr.y - l.y)*dy;   // проекция cr
        if (vm > 0 || (vm == 0 && tr < 0)) {
            ri = prev_ccw(ri, R.n); continue;
        }

        Point cl = L.points[next_ccw(li, L.n)];
        vm = vec_multi(l, r, cl);
        double tl = (cl.x - l.x)*dx + (cl.y - l.y)*dy;   // проекция cl
        if (vm > 0 || (vm == 0 && tl < 0)) {
            li = next_ccw(li, L.n); continue;
        }
        break;
    }

    *l_top = li;
    *r_top = ri;
}

// Находит нижние касательные точки (l_bottom, r_bottom) между левой и правой оболочками
void find_lower_points(Hull L, Hull R, int* l_bottom, int* r_bottom){
    int li = 0;
    int ri = 0;
    for (int i=0; i<L.n; i++){
        if (L.points[i].x > L.points[li].x) li=i;
        else if (L.points[i].x == L.points[li].x && L.points[i].y > L.points[li].y) li=i;
    }
    for (int i=0; i<R.n; i++){
        if (R.points[i].x < R.points[ri].x) ri=i;
        else if (R.points[i].x == R.points[ri].x && R.points[i].y < R.points[ri].y) ri=i;
    }

    while (1){
        Point l = L.points[li], r = R.points[ri];
        Point cr = R.points[next_ccw(ri, R.n)];
        double dx = r.x - l.x, dy = r.y - l.y;
        double dr2 = dx*dx + dy*dy;
        double vm = vec_multi(l, r, cr);
        double tr = (cr.x - l.x)*dx + (cr.y - l.y)*dy;   // проекция cr
        if (vm < 0 || (vm == 0 && tr > dr2)) {
            ri = next_ccw(ri, R.n); continue;
        }

        Point cl = L.points[prev_ccw(li, L.n)];
        vm = vec_multi(l, r, cl);
        double tl = (cl.x - l.x)*dx + (cl.y - l.y)*dy;   // проекция cl
        if (vm < 0 || (vm == 0 && tl > dr2)) {
            li = prev_ccw(li, L.n); continue;
        }
        break;
    }

    *l_bottom = li;
    *r_bottom = ri;
}

// Сливает две выпуклые оболочки L и R в одну, используя найденные касательные
Hull merge(Hull L, Hull R){
    int l_top, r_top, l_bottom, r_bottom;
    find_upper_points(L, R, &l_top, &r_top);
    find_lower_points(L, R, &l_bottom, &r_bottom);
    Point* shell = (malloc)((L.n + R.n)*sizeof(Point));

    int i = 0;
    // Обход правой оболочки от r_bottom до r_top
    for (int j = r_bottom; ; j = next_ccw(j, R.n)){
        shell[i] = R.points[j];
        i++;
        if (j==r_top) {break;}
    }
    // Обход левой оболочки от l_top до l_bottom
    for (int j = l_top; ; j = next_ccw(j, L.n)){
        shell[i] = L.points[j];
        i++;
        if (j==l_bottom) {break;}
    }
    Hull res = {shell, i};
    return res;

}

// Рекурсивный алгоритм построения выпуклой оболочки
Hull hong(Point* points, int left, int right){
    if (right==left){
        Hull h = {&points[left], 1};
        return h;
    }
    if (right==left+1) {
        Hull h = {&points[left], 2};
        return h;
    }
    int idx_median = left + (right-left)/2;
    
    Hull L, R;
    if (right - left < CUTOFF) {
        // мелкая подзадача — последовательно, без task
        L = hong(points, left, idx_median);
        R = hong(points, idx_median + 1, right);
        return merge(L, R);
    }
    #pragma omp task shared(L)
    L = hong(points, left, idx_median);
    #pragma omp task shared(R)
    R = hong(points, idx_median+1, right);
    #pragma omp taskwait
    return merge(L, R);
}

int main(int argc, char** argv) {
    double start, finish; 
    
    int thread_count = strtol (argv [1], NULL, 10 );
    int N;
    scanf("%d", &N);
    Point* points = malloc(N * sizeof(Point));
    read_points(points, N);
    
    qsort(points, N, sizeof(Point), compare_by_x_then_y);

    // Проверка, все ли точки лежат на одной прямой
    int collinear = 1;
    for (int i = 2; i < N; i++) {
        if (vec_multi(points[0], points[1], points[i]) != 0.0) {
            collinear = 0;
            break;
        }
    }
    // Вырожденный случай: все точки коллинеарны — оболочка из двух крайних точек
    if (collinear) {
        printf("2\n%g %g\n%g %g\n", points[0].x, points[0].y, points[N-1].x, points[N-1].y);
        FILE* fp = fopen("points.txt", "w");
        for (int i = 0; i < N; i++)
            fprintf(fp, "%g %g\n", points[i].x, points[i].y);
        fclose(fp);

        FILE* fh = fopen("hull.txt", "w");
        fprintf(fh, "%g %g\n%g %g\n", points[0].x, points[0].y, points[N-1].x, points[N-1].y);
        fclose(fh);
        free(points);
        return 0;
    }

    Hull result;
    // Запуск таймера
    GET_TIME(start); 
    #pragma omp parallel num_threads(thread_count)
    #pragma omp single
    result = hong(points, 0, N-1);

    // Остановка таймера
    GET_TIME(finish);
    // Удаление коллинеарных промежуточных точек из результата
    if (result.n >= 3){
        Hull clean;
        clean.points = malloc(result.n * sizeof(Point));
        clean.n = 0;
        for (int i = 0; i < result.n; i++) {
            Point a = result.points[next_ccw(i, result.n)];
            Point b = result.points[i];
            Point c = result.points[prev_ccw(i, result.n)];
            if (vec_multi(a, b, c) != 0.0)
                clean.points[clean.n++] = b;
        }
        result = clean;
    }
    printf("TIME %.6f\n", finish - start);

    // Вывод размера и координат вершин оболочки
    printf("%d\n", result.n);
    for (int i = 0; i<result.n; i++){
        printf("%g %g\n",result.points[i].x, result.points[i].y);
    }
    // Вывод размера и координат вершин оболочки
    FILE* fp = fopen("points.txt", "w");
    for (int i = 0; i < N; i++)
        fprintf(fp, "%g %g\n", points[i].x, points[i].y);
    fclose(fp);

    FILE* fh = fopen("hull.txt", "w");
    for (int i = 0; i < result.n; i++)
        fprintf(fh, "%g %g\n", result.points[i].x, result.points[i].y);
    fclose(fh);
    
    free(points);
    return 0;
}