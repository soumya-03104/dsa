#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

// Utility function to swap two integers
void swap(int *a, int *b);

// Utility function to print an array
void print_array(int arr[], int size);

// Utility function to print a 2D array
void print_2d_array(int **arr, int rows, int cols);

// Utility function to allocate a 2D array
int **allocate_2d_array(int rows, int cols);

// Utility function to free a 2D array
void free_2d_array(int **arr, int rows);

// Utility function to generate random array
int *generate_random_array(int size, int min_val, int max_val);

// Utility function to copy array
int *copy_array(int src[], int size);

// Utility function to measure execution time
double measure_time(void (*func)(void *), void *arg);

// Utility function for comparison (for qsort)
int compare_ints(const void *a, const void *b);

#endif // UTILS_H