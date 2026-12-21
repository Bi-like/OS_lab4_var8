/* Реализация №1: метод прямоугольников + пузырьковая сортировка */
#include <math.h>
#include "contracts.h"

float sin_integral(float a, float b, float e) {
    if (e <= 0.0f || a == b) return 0.0f;
    int sign = 1;
    if (a > b) { float t = a; a = b; b = t; sign = -1; }
    double sum = 0.0, x = a;
    while (x < b) {
        double h = (x + e > b) ? (b - x) : e;   /* последний неполный шаг */
        sum += sin(x) * h;                      /* левые прямоугольники */
        x += h;
    }
    return (float)(sign * sum);
}

int *sort(int *array, size_t n) {
    if (!array || n < 2) return array;
    for (size_t i = 0; i + 1 < n; i++) {
        int swapped = 0;
        for (size_t j = 0; j + 1 < n - i; j++) {
            if (array[j] > array[j + 1]) {
                int t = array[j]; array[j] = array[j + 1]; array[j + 1] = t;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
    return array;
}
