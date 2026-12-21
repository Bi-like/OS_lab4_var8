#ifndef CONTRACTS_H
#define CONTRACTS_H
#include <stddef.h>

/* Контракт 1: интеграл sin(x) на [a, b] с шагом e */
float sin_integral(float a, float b, float e);

/* Контракт 9: сортировка целочисленного массива (на месте), возвращает array */
int *sort(int *array, size_t n);

#endif
