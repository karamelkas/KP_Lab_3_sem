#ifndef LIB_H
#define LIB_H

#ifdef _WIN32
#define API __declspec(dllexport)
#else
#define API
#endif

/* Заполняет и печатает данные, ищет наибольший отрицательный элемент.
   Возвращает 1, если он найден (значение в *result), иначе 0. */
API int process(int *result);

#endif
