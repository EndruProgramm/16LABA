#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
int find_min_multiple_index(double* ptr_array, int n, int k);

int main() {
    setlocale(LC_ALL, "Russian");

    double* ptr_array = NULL;
    double* new_array = NULL;
    int size = 0;
    int k = 0;
    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Ошибка: некорректный размер массива.\n");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);

    new_array = calc_elements(ptr_array, size);
    if (new_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }
    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    printf("\nПреобразованный массив:\n");
    put_elements(new_array, size);

    printf("\nВведите целое число k для проверки кратности: ");
    if (scanf("%d", &k) != 1 || k == 0) {
        printf("Ошибка: k должно быть целым числом, не равным нулю.\n");
    }
    else {
        int pos = find_min_multiple_index(ptr_array, size, k);
        if (pos != -1) {
            printf("Порядковый номер минимального элемента, кратного %d: %d (значение: %.2lf)\n",
                k, pos, ptr_array[pos - 1]);
        }
        else {
            printf("В массиве нет целых элементов, кратных %d.\n", k);
        }
    }

    free(ptr_array);
    free(new_array);

    return 0;
}

double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        ptr_array[i] = (double)(i * i - 4 * i + 3);
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    double* res_array = (double*)malloc(size * sizeof(double));
    if (res_array == NULL) {
        return NULL;
    }

    for (int i = 0; i < size; i++) {
       
        res_array[i] = ptr_array[i] * 2.0;
    }
    return res_array;
}

int put_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("[%d] = %.2lf\t", i, ptr_array[i]);
    }
    printf("\n");
    return 0;
}

int find_min_multiple_index(double* ptr_array, int n, int k) {
    int min_index = -1;
    double min_val = 0.0;

    for (int i = 0; i < n; i++) {
        if (floor(ptr_array[i]) == ptr_array[i]) {
            long long int_val = (long long)ptr_array[i];
            if (int_val % k == 0) {
                if (min_index == -1 || ptr_array[i] < min_val) {
                    min_val = ptr_array[i];
                    min_index = i;
                }
            }
        }
    }
    return (min_index != -1) ? (min_index + 1) : -1;
}
