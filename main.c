#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#define MATRIX_LIB "matrix.dll"
#define ARRAY_LIB  "array.dll"
#else
#include <dlfcn.h>
#define MATRIX_LIB "./libmatrix.so"
#define ARRAY_LIB  "./libarray.so"
#endif

typedef int (*process_fn)(int *);

/* загружает библиотеку, вызывает process и выгружает */
static int load_run(const char *name, int *result)
{
    process_fn fn;
    int found = 0;
#ifdef _WIN32
    HMODULE lib = LoadLibraryA(name);
    if (!lib) {
        printf("Не удалось открыть %s\n", name);
        return 0;
    }
    fn = (process_fn)GetProcAddress(lib, "process");
#else
    void *lib = dlopen(name, RTLD_LAZY);
    if (!lib) {
        printf("%s\n", dlerror());
        return 0;
    }
    *(void **)&fn = dlsym(lib, "process");
#endif
    if (fn)
        found = fn(result);
    else
        printf("Функция process не найдена\n");
#ifdef _WIN32
    FreeLibrary(lib);
#else
    dlclose(lib);
#endif
    return found;
}

int main(void)
{
    int choice, value, m = 0, b = 0, has_m = 0, has_b = 0;

#ifdef _WIN32
    SetConsoleOutputCP(65001);   /* UTF-8 */
#endif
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
