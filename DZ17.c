#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>

int is_prime(int number) 
{
    if (number < 2) 
    {
        return 0;
    }
    for (int divisor = 2; divisor * divisor <= number; divisor++) {
        if (number % divisor == 0) {
            return 0;
        }
    }
    return 1;
}

int* collect_from_first_prime(const int* source_array, int source_size, int* result_size) 
{
    *result_size = 0;

    if (source_array == NULL || source_size <= 0) {
        return NULL;
    }

    int first_prime_index = -1;
    for (int i = 0; i < source_size; i++) 
    {
        if (is_prime(source_array[i]))
        {
            first_prime_index = i;
            break;
        }
    }

    if (first_prime_index == -1) {
        return NULL;
    }

    int* result_array = NULL;
    int current_size = 0;

    for (int i = first_prime_index; i < source_size; i++) {
        int new_size = current_size + 1;
        int* temp_array = (int*)realloc(result_array, (size_t)new_size * sizeof(int));
        if (temp_array == NULL) {
            free(result_array);
            *result_size = 0;
            return NULL;
        }

        result_array = temp_array;
        result_array[current_size] = source_array[i];
        current_size = new_size;
    }

    *result_size = current_size;
    return result_array;
}

int main(void) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "RUS");

    int array_size = 0;
    printf("Введите количество элементов исходного массива: ");
    if (scanf("%d", &array_size) != 1 || array_size <= 0) {
        printf("Ошибка: некорректный размер массива.\n");
        return 1;
    }

    int* source_array = (int*)malloc((size_t)array_size * sizeof(int));
    if (source_array == NULL) {
        printf("Ошибка выделения памяти под исходный массив.\n");
        return 1;
    }

    printf("Введите %d целых чисел:\n", array_size);
    for (int i = 0; i < array_size; i++) {
        if (scanf("%d", &source_array[i]) != 1) {
            printf("Ошибка ввода элемента.\n");
            free(source_array);
            return 1;
        }
    }

    int filtered_size = 0;
    int* filtered_array = collect_from_first_prime(source_array, array_size, &filtered_size);

    if (filtered_array == NULL || filtered_size == 0) {
        printf("Простые числа в исходном массиве не найдены (возвращён NULL, размер: 0).\n");
    }
    else {
        printf("Новый массив начиная с первого простого числа (размер %d):\n", filtered_size);
        for (int i = 0; i < filtered_size; i++) {
            printf("%d ", filtered_array[i]);
        }
        printf("\n");
    }

    free(filtered_array);
    free(source_array);

    return 0;
}