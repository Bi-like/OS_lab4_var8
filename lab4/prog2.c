/* Программа №2: библиотеки загружаются во время исполнения через dlopen */
#include <dlfcn.h>
#include "common_io.h"

static const char *LIBS[2] = { "./libimpl1.so", "./libimpl2.so" };

/* Указатели на функции контрактов (используются в common_io.h через макросы) */
static float (*p_sin_integral)(float, float, float);
static int *(*p_sort)(int *, size_t);

/* common_io.h вызывает sin_integral / sort — перенаправляем на указатели */
float sin_integral(float a, float b, float e) { return p_sin_integral(a, b, e); }
int *sort(int *array, size_t n) { return p_sort(array, n); }

static void *handle;

static int load(int idx) {
    if (handle) dlclose(handle);
    handle = dlopen(LIBS[idx], RTLD_LAZY);
    if (!handle) { fprintf(stderr, "dlopen: %s\n", dlerror()); return -1; }
    p_sin_integral = (float (*)(float, float, float))dlsym(handle, "sin_integral");
    p_sort = (int *(*)(int *, size_t))dlsym(handle, "sort");
    if (!p_sin_integral || !p_sort) { fprintf(stderr, "dlsym: %s\n", dlerror()); return -1; }
    printf("Загружена библиотека %s\n", LIBS[idx]);
    return 0;
}

int main(void) {
    int cur = 0;
    if (load(cur)) return 1;
    printf("Команды: 0 (переключить реализацию) | 1 A B e | 2 x1 ... xM\n");
    char line[4096];
    while (fgets(line, sizeof line, stdin)) {
        char *p = line;
        while (*p == ' ') p++;
        if (*p == '0') { if (load(cur ^ 1) == 0) cur ^= 1; else load(cur); }
        else if (*p == '1') run_sin_integral(p + 1);
        else if (*p == '2') run_sort(p + 1);
        else if (*p == '\n' || *p == 0) continue;
        else printf("Неизвестная команда\n");
    }
    if (handle) dlclose(handle);
    return 0;
}
