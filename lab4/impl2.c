/* Реализация №2: метод трапеций + сортировка Хоара */
#include <math.h>
#include "contracts.h"

float sin_integral(float a, float b, float e) {
    if (e <= 0.0f || a == b) return 0.0f;
    int sign = 1;
    if (a > b) { float t = a; a = b; b = t; sign = -1; }
    double sum = 0.0, x = a;
    while (x < b) {
        double h = (x + e > b) ? (b - x) : e;
        sum += (sin(x) + sin(x + h)) / 2.0 * h;
        x += h;
    }
    return (float)(sign * sum);
}

static void hoare(int *a, long lo, long hi) {
    if (lo >= hi) return;
    int pivot = a[lo + (hi - lo) / 2];
    long i = lo - 1, j = hi + 1;
    for (;;) {
        do i++; while (a[i] < pivot);
        do j--; while (a[j] > pivot);
        if (i >= j) break;
        int t = a[i]; a[i] = a[j]; a[j] = t;
    }
    hoare(a, lo, j);
    hoare(a, j + 1, hi);
}

int *sort(int *array, size_t n) {
    if (!array || n < 2) return array;
    hoare(array, 0, (long)n - 1);
    return array;
}
