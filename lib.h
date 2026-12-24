#ifndef LIB_H
#define LIB_H

#define API __declspec(dllexport)

/* Заполняет и печатает данные, ищет наибольший отрицательный элемент.
   Возвращает 1, если он найден (значение в *result), иначе 0. */
API int process(int *result);

#endif
