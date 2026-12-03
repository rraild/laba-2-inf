#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define N 8

int main(void)
{
    double a[N];
    int mode;

    printf("1 — ввод с клавиатуры, 2 — случайные числа. Ваш выбор: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        fprintf(stderr, "Введите 1 или 2.\n");
        return 1;
    }

    if (mode == 1) {
        printf("Введите %d чисел (дробная часть через точку):\n", N);
    }

    for (int i = 0; i < N; i++) {
        if (mode == 1) {
            if (scanf("%lf", &a[i]) != 1 || !isfinite(a[i])) {
                fprintf(stderr, "Элемент a[%d]: ожидалось конечное число.\n", i);
                return 1;
            }
        } else {
            a[i] = (rand() % 21 - 10) / 2.0;
        }
    }

    printf("\nАдрес массива: %p\nИсходный массив:\n", (void *)&a);
    for (int i = 0; i < N; i++) {
        printf("a[%d] = %.17g, адрес %p\n", i, a[i], (void *)&a[i]);
    }

    int first = 0;
    while (first < N && a[first] >= 0) {
        first++;
    }

    if (first == N) {
        printf("\nОтрицательных элементов нет. Минимума между ними нет.\n");
    } else {
        int last = N - 1;
        while (a[last] >= 0) {
            last--;
        }

        printf("\nПервый отрицательный: a[%d] = %.17g\n", first, a[first]);
        printf("Последний отрицательный: a[%d] = %.17g\n", last, a[last]);
        if (last - first <= 1) {
            printf("Между ними нет элементов.\n");
        } else {
            int min = first + 1;
            for (int i = min; i < last; i++) {
                if (a[i] < a[min]) {
                    min = i;
                }
            }
            printf("Минимум между ними: a[%d] = %.17g\n", min, a[min]);
        }
    }

    int kept = 0;
    for (int i = 0; i < N; i++) {
        if (a[i] < -1 || a[i] > 1) {
            a[kept] = a[i];
            kept++;
        }
    }
    for (int i = kept; i < N; i++) {
        a[i] = 0;
    }

    printf("\nУдалено элементов: %d\nМассив после сжатия:", N - kept);
    for (int i = 0; i < N; i++) {
        printf(" %.17g", a[i]);
    }
    printf("\n");

    return 0;
}
