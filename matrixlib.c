#include <stdio.h>
#include <stdlib.h>
#include "lib.h"
#define ROWS 7
#define COLS 8

API int process(int *result)
{
    int a[ROWS][COLS], i, j, found = 0;

    printf("Матрица A:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            a[i][j] = rand() % 101 - 50;
            printf("%4d", a[i][j]);
            if (a[i][j] < 0 && (!found || a[i][j] > *result)) {
                *result = a[i][j];
                found = 1;
            }
        }
        printf("\n");
    }
    return found;
}
