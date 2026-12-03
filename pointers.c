#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define N 8

void print_step(const char *step, const double *p, const double *end)
{
    printf("  %s: %p%s\n", step, (void *)p,
           p == end ? " (сразу за массивом)" : "");
}

int main(void)
{
    double a[N];
    double *end = a + N;
    int mode;

    printf("1 — ввод с клавиатуры, 2 — случайные числа. Ваш выбор: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        fprintf(stderr, "Введите 1 или 2.\n");
        return 1;
    }

    if (mode == 1) {
        printf("Введите %d чисел (дробная часть через точку):\n", N);
    }

    printf("Заполнение массива:\n");
    for (double *p = a; p < end;) {
        if (mode == 1) {
            if (scanf("%lf", p) != 1 || !isfinite(*p)) {
                fprintf(stderr, "Элемент a[%td]: ожидалось конечное число.\n", p - a);
                return 1;
            }
        } else {
            *p = (rand() % 21 - 10) / 2.0;
        }
        p++;
        print_step("p++", p, end);
    }

    printf("\nАдрес массива: %p\nИсходный массив:\n", (void *)&a);
    for (double *p = a; p < end;) {
        printf("a[%td] = %.17g, адрес %p\n", p - a, *p, (void *)p);
        p++;
        print_step("p++", p, end);
    }

    printf("\nПоиск отрицательных границ:\n");
    double *first = a;
    while (first < end && *first >= 0) {
        first++;
        print_step("first++", first, end);
    }

    if (first == end) {
        printf("Отрицательных элементов нет. Минимума между ними нет.\n");
    } else {
        double *last = end - 1;
        while (*last >= 0) {
            last--;
            print_step("last--", last, end);
        }

        printf("Первый отрицательный: a[%td] = %.17g\n", first - a, *first);
        printf("Последний отрицательный: a[%td] = %.17g\n", last - a, *last);
        if (last - first <= 1) {
            printf("Между ними нет элементов.\n");
        } else {
            printf("Поиск минимума:\n");
            double *min = first + 1;
            for (double *p = min; p < last;) {
                if (*p < *min) {
                    min = p;
                }
                p++;
                print_step("p++", p, end);
            }
            printf("Минимум между ними: a[%td] = %.17g\n", min - a, *min);
        }
    }

    printf("\nСжатие массива:\n");
    double *write = a;
    for (double *p = a; p < end;) {
        if (*p < -1 || *p > 1) {
            *write = *p;
            write++;
            print_step("write++", write, end);
        }
        p++;
        print_step("p++", p, end);
    }
    printf("Удалено элементов: %td\nЗаполнение хвоста нулями:\n", end - write);
    while (write < end) {
        *write = 0;
        write++;
        print_step("write++", write, end);
    }

    printf("Адреса при обходе результата:\n");
    for (double *p = a; p < end;) {
        printf("a[%td] = %.17g\n", p - a, *p);
        p++;
        print_step("p++", p, end);
    }

    return 0;
}
