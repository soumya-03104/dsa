#ifndef SORTING_H
#define SORTING_H

#include <stdio.h>
#include <stdlib.h>
#include "../include/utils.h"
#include "../include/arrays.h"

// Function prototypes for sorting algorithms
void insertion_sort(int arr[], int n);
void insertion_sort_recursive(int arr[], int n);
void merge_sort(int arr[], int left, int right);
void merge(int arr[], int left, int mid, int right);
void quick_sort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
void quick_sort_random_pivot(int arr[], int low, int high);
int partition_random_pivot(int arr[], int low, int high);
void quick_sort_median_of_three(int arr[], int low, int high);
int partition_median_of_three(int arr[], int low, int high);
void bucket_sort(int arr[], int n);
void counting_sort(int arr[], int n, int max_val);
void radix_sort(int arr[], int n);

// Helper functions for sorting
void swap(int *a, int *b);
int get_max(int arr[], int n);
int get_min(int arr[], int n);
int get_digit(int num, int exp);

// Function to verify if array is sorted
int is_sorted(int arr[], int n);

// Function to print sorting information
void print_sorting_info(const char *algorithm, int n, double time_taken);

#endif // SORTING_H