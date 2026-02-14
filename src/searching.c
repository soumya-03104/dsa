#include "../include/searching.h"
#include "../include/utils.h"
#include "../include/sorting.h"

// Linear Search (Iterative)
int linear_search(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1; // Element not found
}

// Linear Search (Recursive)
int linear_search_recursive(int arr[], int n, int key) {
    if (n == 0) {
        return -1; // Element not found
    }
    
    if (arr[n - 1] == key) {
        return n - 1;
    }
    
    return linear_search_recursive(arr, n - 1, key);
}

// Binary Search (Iterative)
int binary_search(int arr[], int left, int right, int key) {
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (arr[mid] == key) {
            return mid;
        }
        
        if (arr[mid] < key) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return -1; // Element not found
}

// Binary Search (Recursive)
int binary_search_recursive(int arr[], int left, int right, int key) {
    if (left > right) {
        return -1; // Element not found
    }
    
    int mid = left + (right - left) / 2;
    
    if (arr[mid] == key) {
        return mid;
    }
    
    if (arr[mid] < key) {
        return binary_search_recursive(arr, mid + 1, right, key);
    } else {
        return binary_search_recursive(arr, left, mid - 1, key);
    }
}

// Helper function to generate a sorted array
int* generate_sorted_array(int n) {
    int *arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        arr[i] = i * 2; // Generate even numbers to ensure uniqueness
    }
    return arr;
}

// Function to print search information
void print_search_info(const char *algorithm, int n, int key, int index, double time_taken) {
    if (index != -1) {
        printf("%s - Array size: %d, Key: %d, Found at index: %d, Time taken: %f seconds\n", 
               algorithm, n, key, index, time_taken);
    } else {
        printf("%s - Array size: %d, Key: %d, Not found, Time taken: %f seconds\n", 
               algorithm, n, key, time_taken);
    }
}