#include "../include/utils.h"

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void print_array(int arr[], int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

void print_2d_array(int **arr, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        printf("[");
        for (int j = 0; j < cols; j++) {
            printf("%d", arr[i][j]);
            if (j < cols - 1) {
                printf(", ");
            }
        }
        printf("]\n");
    }
}

int **allocate_2d_array(int rows, int cols) {
    int **arr = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        arr[i] = (int *)malloc(cols * sizeof(int));
    }
    return arr;
}

void free_2d_array(int **arr, int rows) {
    for (int i = 0; i < rows; i++) {
        free(arr[i]);
    }
    free(arr);
}

int *generate_random_array(int size, int min_val, int max_val) {
    int *arr = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = min_val + rand() % (max_val - min_val + 1);
    }
    return arr;
}

int *copy_array(int src[], int size) {
    int *dest = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        dest[i] = src[i];
    }
    return dest;
}

double measure_time(void (*func)(void *), void *arg) {
    clock_t start, end;
    start = clock();
    func(arg);
    end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

int compare_ints(const void *a, const void *b) {
    int arg1 = *(const int *)a;
    int arg2 = *(const int *)b;
    return (arg1 > arg2) - (arg1 < arg2);
}