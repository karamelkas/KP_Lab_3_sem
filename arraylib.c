#include <stdio.h>
#include <stdlib.h>
#include "lib.h"
#define N 76

API int process(int *result)
{
    int b[N], i, found = 0;

    printf("Массив B:\n");
    for (i = 0; i < N; i++) {
        b[i] = rand() % 101 - 50;
        printf("%4d", b[i]);
        if ((i + 1) % 10 == 0)
            printf("\n");
        if (b[i] < 0 && (!found || b[i] > *result)) {
            *result = b[i];
            found = 1;
        }
    }
    printf("\n");
    return found;
}
