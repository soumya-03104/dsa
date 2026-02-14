#ifndef ARRAYS_H
#define ARRAYS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Dynamic Array Structure
typedef struct {
    int *data;
    int size;
    int capacity;
} DynamicArray;

// Function prototypes for Dynamic Array
DynamicArray* create_dynamic_array(int capacity);
void resize_dynamic_array(DynamicArray *arr, int new_capacity);
void push_back_dynamic_array(DynamicArray *arr, int value);
int pop_back_dynamic_array(DynamicArray *arr);
void insert_dynamic_array(DynamicArray *arr, int index, int value);
int delete_dynamic_array(DynamicArray *arr, int index);
int get_dynamic_array(DynamicArray *arr, int index);
void set_dynamic_array(DynamicArray *arr, int index, int value);
void free_dynamic_array(DynamicArray *arr);
void print_dynamic_array(DynamicArray *arr);

// Prefix Sum Array Structure
typedef struct {
    int *prefix_sum;
    int size;
} PrefixSumArray;

// Function prototypes for Prefix Sum Array
PrefixSumArray* create_prefix_sum_array(int arr[], int size);
int get_prefix_sum(PrefixSumArray *psa, int l, int r);
void free_prefix_sum_array(PrefixSumArray *psa);

// 2D Array Structure
typedef struct {
    int **data;
    int rows;
    int cols;
} Matrix2D;

// Function prototypes for 2D Array
Matrix2D* create_matrix2d(int rows, int cols);
void free_matrix2d(Matrix2D *matrix);
void print_matrix2d(Matrix2D *matrix);
Matrix2D* transpose_matrix2d(Matrix2D *matrix);
Matrix2D* multiply_matrix2d(Matrix2D *a, Matrix2D *b);

#endif // ARRAYS_H