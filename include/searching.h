#ifndef SEARCHING_H
#define SEARCHING_H

#include <stdio.h>
#include <stdlib.h>

// Function prototypes for searching algorithms
int linear_search(int arr[], int n, int key);
int linear_search_recursive(int arr[], int n, int key);
int binary_search(int arr[], int left, int right, int key);
int binary_search_recursive(int arr[], int left, int right, int key);

// Helper functions for searching
int* generate_sorted_array(int n);
void print_search_info(const char *algorithm, int n, int key, int index, double time_taken);

#endif // SEARCHING_H