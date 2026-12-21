/* Программа №1: библиотека подключается на этапе линковки */
#include "common_io.h"

int main(void) {
    char line[4096];
    printf("Команды: 1 A B e | 2 x1 ... xM\n");
    while (fgets(line, sizeof line, stdin)) {
        char *p = line;
        while (*p == ' ') p++;
        if (*p == '1') run_sin_integral(p + 1);
        else if (*p == '2') run_sort(p + 1);
        else if (*p == '\n' || *p == 0) continue;
        else printf("Неизвестная команда\n");
    }
    return 0;
}
