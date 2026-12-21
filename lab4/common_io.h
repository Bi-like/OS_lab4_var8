#ifndef COMMON_IO_H
#define COMMON_IO_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contracts.h"

/* Разбор и выполнение команд "1 a b e" и "2 x1 x2 ... xM" */
static void run_sin_integral(char *args) {
    float a, b, e;
    if (sscanf(args, "%f %f %f", &a, &b, &e) != 3) {
        printf("Использование: 1 A B e\n");
        return;
    }
    printf("sin_integral(%g, %g, %g) = %f\n", a, b, e, sin_integral(a, b, e));
}

static void run_sort(char *args) {
    size_t cap = 16, n = 0;
    int *arr = malloc(cap * sizeof(int));
    char *tok = strtok(args, " \t\n");
    while (tok) {
        char *end;
        long v = strtol(tok, &end, 10);
        if (*end) { printf("Некорректное число: %s\n", tok); free(arr); return; }
        if (n == cap) { cap *= 2; arr = realloc(arr, cap * sizeof(int)); }
        arr[n++] = (int)v;
        tok = strtok(NULL, " \t\n");
    }
    if (n == 0) { printf("Использование: 2 x1 x2 ... xM\n"); free(arr); return; }
    int *res = sort(arr, n);
    printf("sort:");
    for (size_t i = 0; i < n; i++) printf(" %d", res[i]);
    printf("\n");
    free(arr);
}
#endif
