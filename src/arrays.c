#include "../include/arrays.h"
#include "../include/utils.h"

// Dynamic Array Implementation
DynamicArray* create_dynamic_array(int capacity) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(capacity * sizeof(int));
    arr->size = 0;
    arr->capacity = capacity;
    return arr;
}

void resize_dynamic_array(DynamicArray *arr, int new_capacity) {
    arr->data = (int*)realloc(arr->data, new_capacity * sizeof(int));
    arr->capacity = new_capacity;
}

void push_back_dynamic_array(DynamicArray *arr, int value) {
    if (arr->size == arr->capacity) {
        resize_dynamic_array(arr, arr->capacity * 2);
    }
    arr->data[arr->size++] = value;
}

int pop_back_dynamic_array(DynamicArray *arr) {
    if (arr->size == 0) {
        printf("Error: Dynamic array is empty\n");
        return -1;
    }
    return arr->data[--arr->size];
}

void insert_dynamic_array(DynamicArray *arr, int index, int value) {
    if (index < 0 || index > arr->size) {
        printf("Error: Index out of bounds\n");
        return;
    }
    
    if (arr->size == arr->capacity) {
        resize_dynamic_array(arr, arr->capacity * 2);
    }
    
    // Shift elements to the right
    for (int i = arr->size; i > index; i--) {
        arr->data[i] = arr->data[i-1];
    }
    arr->data[index] = value;
    arr->size++;
}

int delete_dynamic_array(DynamicArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        printf("Error: Index out of bounds\n");
        return -1;
    }
    
    int value = arr->data[index];
    
    // Shift elements to the left
    for (int i = index; i < arr->size - 1; i++) {
        arr->data[i] = arr->data[i+1];
    }
    arr->size--;
    
    // Resize if array is too empty
    if (arr->size > 0 && arr->size < arr->capacity / 4) {
        resize_dynamic_array(arr, arr->capacity / 2);
    }
    
    return value;
}

int get_dynamic_array(DynamicArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        printf("Error: Index out of bounds\n");
        return -1;
    }
    return arr->data[index];
}

void set_dynamic_array(DynamicArray *arr, int index, int value) {
    if (index < 0 || index >= arr->size) {
        printf("Error: Index out of bounds\n");
        return;
    }
    arr->data[index] = value;
}

void free_dynamic_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void print_dynamic_array(DynamicArray *arr) {
    printf("Dynamic Array [size=%d, capacity=%d]: ", arr->size, arr->capacity);
    for (int i = 0; i < arr->size; i++) {
        printf("%d", arr->data[i]);
        if (i < arr->size - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

// Prefix Sum Array Implementation
PrefixSumArray* create_prefix_sum_array(int arr[], int size) {
    PrefixSumArray *psa = (PrefixSumArray*)malloc(sizeof(PrefixSumArray));
    psa->prefix_sum = (int*)malloc(size * sizeof(int));
    psa->size = size;
    
    psa->prefix_sum[0] = arr[0];
    for (int i = 1; i < size; i++) {
        psa->prefix_sum[i] = psa->prefix_sum[i-1] + arr[i];
    }
    
    return psa;
}

int get_prefix_sum(PrefixSumArray *psa, int l, int r) {
    if (l < 0 || r >= psa->size || l > r) {
        printf("Error: Invalid range\n");
        return -1;
    }
    
    if (l == 0) {
        return psa->prefix_sum[r];
    }
    return psa->prefix_sum[r] - psa->prefix_sum[l-1];
}

void free_prefix_sum_array(PrefixSumArray *psa) {
    free(psa->prefix_sum);
    free(psa);
}

// 2D Array Implementation
Matrix2D* create_matrix2d(int rows, int cols) {
    Matrix2D *matrix = (Matrix2D*)malloc(sizeof(Matrix2D));
    matrix->data = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        matrix->data[i] = (int*)malloc(cols * sizeof(int));
    }
    matrix->rows = rows;
    matrix->cols = cols;
    return matrix;
}

void free_matrix2d(Matrix2D *matrix) {
    for (int i = 0; i < matrix->rows; i++) {
        free(matrix->data[i]);
    }
    free(matrix->data);
    free(matrix);
}

void print_matrix2d(Matrix2D *matrix) {
    printf("Matrix [%dx%d]:\n", matrix->rows, matrix->cols);
    for (int i = 0; i < matrix->rows; i++) {
        printf("[");
        for (int j = 0; j < matrix->cols; j++) {
            printf("%d", matrix->data[i][j]);
            if (j < matrix->cols - 1) {
                printf(", ");
            }
        }
        printf("]\n");
    }
}

Matrix2D* transpose_matrix2d(Matrix2D *matrix) {
    Matrix2D *transposed = create_matrix2d(matrix->cols, matrix->rows);
    
    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            transposed->data[j][i] = matrix->data[i][j];
        }
    }
    
    return transposed;
}

Matrix2D* multiply_matrix2d(Matrix2D *a, Matrix2D *b) {
    if (a->cols != b->rows) {
        printf("Error: Matrix dimensions do not match for multiplication\n");
        return NULL;
    }
    
    Matrix2D *result = create_matrix2d(a->rows, b->cols);
    
    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            result->data[i][j] = 0;
            for (int k = 0; k < a->cols; k++) {
                result->data[i][j] += a->data[i][k] * b->data[k][j];
            }
        }
    }
    
    return result;
}