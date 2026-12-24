#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <dlfcn.h>
#define MATRIX_LIB "./libmatrix.so"
#define ARRAY_LIB  "./libarray.so"

typedef int (*process_fn)(int *);

/* загружает библиотеку, вызывает process и выгружает */
static int load_run(const char *name, int *result)
{
    process_fn fn;
    int found = 0;
    void *lib = dlopen(name, RTLD_LAZY);
    if (!lib) {
        printf("%s\n", dlerror());
        return 0;
    }
    *(void **)&fn = dlsym(lib, "process");
    if (fn)
        found = fn(result);
    else
        printf("Функция process не найдена\n");
    dlclose(lib);
    return found;
}

int main(void)
{
    int choice, value, m = 0, b = 0, has_m = 0, has_b = 0;

    for (;;) {
        printf("\n1 - матрица A (7x8)\n2 - массив B (76)\n0 - выход\n> ");
        if (scanf("%d", &choice) != 1 || choice == 0)
            break;
        if (choice != 1 && choice != 2) {
            printf("Нет такого пункта\n");
            continue;
        }
        /* при MinGW у каждой DLL общий с программой msvcrt, srand действует и в ней */
        srand((unsigned)time(NULL) + choice);
        if (!load_run(choice == 1 ? MATRIX_LIB : ARRAY_LIB, &value)) {
            printf("Отрицательных элементов нет или ошибка загрузки\n");
            continue;
        }
        printf("Наибольший отрицательный элемент: %d\n", value);
        if (choice == 1) { m = value; has_m = 1; }
        else             { b = value; has_b = 1; }
        if (has_m && has_b)
            printf("Сумма наибольших отрицательных A и B: %d\n", m + b);
    }
    return 0;
}
