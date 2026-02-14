#include "../include/sorting.h"

// Helper function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Helper function to get maximum value in array
int get_max(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Helper function to get minimum value in array
int get_min(int arr[], int n) {
    int min = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

// Helper function to get a specific digit
int get_digit(int num, int exp) {
    return (num / exp) % 10;
}

// Function to verify if array is sorted
int is_sorted(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0;
        }
    }
    return 1;
}

// Function to print sorting information
void print_sorting_info(const char *algorithm, int n, double time_taken) {
    printf("%s - Array size: %d, Time taken: %f seconds\n", algorithm, n, time_taken);
}

// Insertion Sort (Iterative)
void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Insertion Sort (Recursive)
void insertion_sort_recursive(int arr[], int n) {
    if (n <= 1) {
        return;
    }
    
    insertion_sort_recursive(arr, n - 1);
    
    int last = arr[n - 1];
    int j = n - 2;
    
    while (j >= 0 && arr[j] > last) {
        arr[j + 1] = arr[j];
        j = j - 1;
    }
    arr[j + 1] = last;
}

// Merge function for merge sort
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    // Create temporary arrays
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    
    // Copy data to temporary arrays
    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }
    
    // Merge the temporary arrays back into arr[left..right]
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    // Copy the remaining elements of L[], if any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    // Copy the remaining elements of R[], if any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    
    free(L);
    free(R);
}

// Merge Sort
void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        // Sort first and second halves
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        
        // Merge the sorted halves
        merge(arr, left, mid, right);
    }
}

// Partition function for quick sort (last element as pivot)
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// Quick Sort (last element as pivot)
void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

// Partition function for quick sort with random pivot
int partition_random_pivot(int arr[], int low, int high) {
    // Generate a random index between low and high
    int random = low + rand() % (high - low + 1);
    
    // Swap the random element with the last element
    swap(&arr[random], &arr[high]);
    
    return partition(arr, low, high);
}

// Quick Sort with random pivot
void quick_sort_random_pivot(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition_random_pivot(arr, low, high);
        
        quick_sort_random_pivot(arr, low, pi - 1);
        quick_sort_random_pivot(arr, pi + 1, high);
    }
}

// Function to choose median of three as pivot
int median_of_three(int arr[], int low, int high) {
    int mid = low + (high - low) / 2;
    
    // Sort the three elements
    if (arr[low] > arr[mid]) {
        swap(&arr[low], &arr[mid]);
    }
    if (arr[low] > arr[high]) {
        swap(&arr[low], &arr[high]);
    }
    if (arr[mid] > arr[high]) {
        swap(&arr[mid], &arr[high]);
    }
    
    // Place the median at arr[high-1]
    swap(&arr[mid], &arr[high - 1]);
    return arr[high - 1];
}

// Partition function for quick sort with median of three
int partition_median_of_three(int arr[], int low, int high) {
    int pivot = median_of_three(arr, low, high);
    int i = low;
    int j = high - 1;
    
    while (1) {
        while (arr[++i] < pivot);
        while (arr[--j] > pivot);
        
        if (i < j) {
            swap(&arr[i], &arr[j]);
        } else {
            break;
        }
    }
    
    swap(&arr[i], &arr[high - 1]);
    return i;
}

// Quick Sort with median of three
void quick_sort_median_of_three(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition_median_of_three(arr, low, high);
        
        quick_sort_median_of_three(arr, low, pi - 1);
        quick_sort_median_of_three(arr, pi + 1, high);
    }
}

// Bucket Sort
void bucket_sort(int arr[], int n) {
    if (n <= 0) {
        return;
    }
    
    // Find minimum and maximum values
    int min_val = get_min(arr, n);
    int max_val = get_max(arr, n);
    
    // Number of buckets
    int num_buckets = n;
    int range = max_val - min_val + 1;
    
    // Create buckets
    DynamicArray **buckets = (DynamicArray**)malloc(num_buckets * sizeof(DynamicArray*));
    for (int i = 0; i < num_buckets; i++) {
        buckets[i] = create_dynamic_array(10);
    }
    
    // Put array elements in different buckets
    for (int i = 0; i < n; i++) {
        int index = ((arr[i] - min_val) * num_buckets) / range;
        push_back_dynamic_array(buckets[index], arr[i]);
    }
    
    // Sort individual buckets using insertion sort
    int index = 0;
    for (int i = 0; i < num_buckets; i++) {
        if (buckets[i]->size > 0) {
            insertion_sort(buckets[i]->data, buckets[i]->size);
            // Concatenate all buckets
            for (int j = 0; j < buckets[i]->size; j++) {
                arr[index++] = buckets[i]->data[j];
            }
        }
        free_dynamic_array(buckets[i]);
    }
    
    free(buckets);
}

// Counting Sort
void counting_sort(int arr[], int n, int max_val) {
    int *count = (int*)calloc(max_val + 1, sizeof(int));
    int *output = (int*)malloc(n * sizeof(int));
    
    // Store count of each element
    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }
    
    // Change count[i] so that count[i] contains the actual
    // position of this element in output array
    for (int i = 1; i <= max_val; i++) {
        count[i] += count[i - 1];
    }
    
    // Build the output array
    for (int i = n - 1; i >= 0; i--) {
        output[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }
    
    // Copy the output array to arr[], so that arr[] now
    // contains sorted elements
    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
    }
    
    free(count);
    free(output);
}

// Radix Sort
void radix_sort(int arr[], int n) {
    if (n <= 0) {
        return;
    }
    
    // Find maximum number to know number of digits
    int max_val = get_max(arr, n);
    
    // Do counting sort for every digit
    for (int exp = 1; max_val / exp > 0; exp *= 10) {
        int *output = (int*)malloc(n * sizeof(int));
        int count[10] = {0};
        
        // Store count of occurrences in count[]
        for (int i = 0; i < n; i++) {
            count[(arr[i] / exp) % 10]++;
        }
        
        // Change count[i] so that count[i] contains the
        // actual position of this digit in output[]
        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }
        
        // Build the output array
        for (int i = n - 1; i >= 0; i--) {
            output[count[(arr[i] / exp) % 10] - 1] = arr[i];
            count[(arr[i] / exp) % 10]--;
        }
        
        // Copy the output array to arr[], so that arr[] now
        // contains sorted numbers according to current digit
        for (int i = 0; i < n; i++) {
            arr[i] = output[i];
        }
        
        free(output);
    }
}