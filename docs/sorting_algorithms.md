# Sorting Algorithms: Code & Time Complexity Analysis

## Table of Contents
1. [Bubble Sort](#1-bubble-sort)
2. [Insertion Sort](#2-insertion-sort)
3. [Merge Sort](#3-merge-sort)
4. [Quick Sort](#4-quick-sort)
5. [Bucket Sort](#5-bucket-sort)
6. [Radix Sort](#6-radix-sort)

---

## 1. Bubble Sort

### Explanation

Bubble Sort is the simplest sorting algorithm. It repeatedly steps through the list, compares adjacent elements, and swaps them if they're in the wrong order. The pass through the list is repeated until no swaps are needed.

**Key Idea:** Large elements "bubble up" to their correct position at the end of the array with each pass, like bubbles rising in water.

**How it works:**
1. Compare first two elements, swap if needed
2. Move to next pair, continue to end
3. Largest element is now at the end
4. Repeat for remaining unsorted portion

### Code

```c
void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        // Flag to optimize if array is already sorted
        int swapped = 0;
        
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        
        // If no swaps occurred, array is sorted
        if (swapped == 0) {
            break;
        }
    }
}
```

### Time Complexity Calculation

**Best Case: O(n)**
- Array is already sorted
- With the `swapped` flag optimization, only one pass needed
- Inner loop runs n-1 times, then breaks
- **T(n) = n - 1 = O(n)**

**Worst Case: O(n²)**
- Array is reverse sorted
- Every comparison results in a swap
- Pass 1: n-1 comparisons
- Pass 2: n-2 comparisons
- ...
- Pass n-1: 1 comparison
- **T(n) = (n-1) + (n-2) + ... + 1 = n(n-1)/2 = O(n²)**

**Average Case: O(n²)**
- On average, elements are randomly distributed
- Expected number of inversions: n(n-1)/4
- **T(n) = O(n²)**

### Space Complexity: O(1)
- In-place sorting, only uses a few extra variables

### Summary Table

| Case | Time Complexity | Condition |
|------|-----------------|-----------|
| Best | O(n) | Already sorted (with optimization) |
| Average | O(n²) | Random order |
| Worst | O(n²) | Reverse sorted |

---

## 2. Insertion Sort

### Explanation

Insertion Sort builds the sorted array one element at a time by repeatedly taking the next element and inserting it into its correct position among the previously sorted elements.

**Key Idea:** Like sorting playing cards in your hand — pick up a card and insert it in the right place among the already-sorted cards.

**How it works:**
1. Start with second element (first is trivially sorted)
2. Compare with elements before it, shifting larger elements right
3. Insert current element in the gap
4. Repeat for remaining elements

### Code

```c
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
```

### Time Complexity Calculation

**Best Case: O(n)**
- Array is already sorted
- Inner while loop never executes (condition `arr[j] > key` is always false)
- Only the outer for loop runs n-1 times
- **T(n) = n - 1 = O(n)**

**Worst Case: O(n²)**
- Array is reverse sorted
- For each element at position i, we shift all i elements before it
- Comparisons: 1 + 2 + 3 + ... + (n-1) = n(n-1)/2
- Shifts: same as comparisons
- **T(n) = Σ(i=1 to n-1) i = n(n-1)/2 = O(n²)**

**Average Case: O(n²)**
- On average, each element shifts i/2 times
- **T(n) = Σ(i=1 to n-1) i/2 = n(n-1)/4 = O(n²)**

### Space Complexity: O(1)
- In-place sorting, only uses a few extra variables

### Summary Table

| Case | Time Complexity | Condition |
|------|-----------------|-----------|
| Best | O(n) | Already sorted |
| Average | O(n²) | Random order |
| Worst | O(n²) | Reverse sorted |

---

## 3. Merge Sort

### Explanation

Merge Sort is a divide-and-conquer algorithm that recursively splits the array in half, sorts each half, then merges the sorted halves back together.

**Key Idea:** It's easier to merge two already-sorted arrays than to sort one unsorted array.

**How it works:**
1. Divide the array into two halves
2. Recursively sort each half
3. Merge the two sorted halves into one sorted array

### Code

```c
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
    
    // Merge the temporary arrays back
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
    
    // Copy remaining elements
    while (i < n1) {
        arr[k++] = L[i++];
    }
    while (j < n2) {
        arr[k++] = R[j++];
    }
    
    free(L);
    free(R);
}

void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        
        merge(arr, left, mid, right);
    }
}
```

### Time Complexity Calculation

**Recurrence Relation:**
```
T(n) = 2T(n/2) + O(n)
```
- `2T(n/2)`: Two recursive calls, each on half the array
- `O(n)`: Merging two sorted halves takes n operations

**Solving using Master Theorem:**
```
T(n) = aT(n/b) + f(n)
where: a = 2, b = 2, f(n) = n

n^(log_b(a)) = n^(log_2(2)) = n^1 = n

Since f(n) = n = Θ(n^(log_b(a)))
Case 2 applies: T(n) = Θ(n log n)
```

**Solving using Recursion Tree:**
```
Level 0:              n                    → n operations
Level 1:         n/2      n/2              → n operations
Level 2:      n/4  n/4  n/4  n/4           → n operations
...
Level log n:   1 1 1 1 1 1 1 1 ...         → n operations

Total levels: log₂(n)
Operations per level: n

T(n) = n × log₂(n) = O(n log n)
```

### All Cases: O(n log n)
- Merge sort always divides array in half
- Merge operation always takes O(n)
- Same complexity regardless of input order

### Space Complexity: O(n)
- Requires temporary arrays for merging

### Summary Table

| Case | Time Complexity | Reason |
|------|-----------------|--------|
| Best | O(n log n) | Always divides in half |
| Average | O(n log n) | Always divides in half |
| Worst | O(n log n) | Always divides in half |

---

## 4. Quick Sort

### Explanation

Quick Sort is another divide-and-conquer algorithm that picks a "pivot" element and partitions the array around it — smaller elements go left, larger go right — then recursively sorts the partitions.

**Key Idea:** A pivot in its final position divides the problem into two independent subproblems.

**How it works:**
1. Choose a pivot element (last, first, random, or median)
2. Partition: move smaller elements left of pivot, larger right
3. Pivot is now in its final sorted position
4. Recursively apply to left and right partitions

### Code

```c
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

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}
```

### Time Complexity Calculation

**Best/Average Case:**

When pivot divides array into roughly equal halves:
```
T(n) = 2T(n/2) + O(n)
```
- Partition takes O(n)
- Same as merge sort: **O(n log n)**

**Worst Case:**

When pivot is always smallest or largest element (e.g., already sorted array with last element as pivot):
```
T(n) = T(n-1) + T(0) + O(n)
T(n) = T(n-1) + O(n)
```

Solving:
```
T(n) = T(n-1) + n
     = T(n-2) + (n-1) + n
     = T(n-3) + (n-2) + (n-1) + n
     = ...
     = T(1) + 2 + 3 + ... + n
     = 1 + 2 + 3 + ... + n
     = n(n+1)/2
     = O(n²)
```

**Average Case Analysis:**

With random pivot selection, expected partition ratio is roughly 1:2 on average:
```
T(n) = T(n/4) + T(3n/4) + n
```

This still gives **O(n log n)** on average.

### Space Complexity: O(log n) to O(n)
- Stack space for recursion
- Best/average: O(log n) depth
- Worst: O(n) depth (unbalanced partitions)

### Summary Table

| Case | Time Complexity | Partition |
|------|-----------------|-----------|
| Best | O(n log n) | Equal halves each time |
| Average | O(n log n) | Random pivot, balanced on average |
| Worst | O(n²) | One element per partition (sorted input) |

---

## 5. Bucket Sort

### Explanation

Bucket Sort distributes elements into a number of buckets, sorts each bucket individually (using another sorting algorithm), then concatenates the buckets.

**Key Idea:** If you can group similar elements together, sorting smaller groups is faster than sorting everything at once.

**How it works:**
1. Create n empty buckets
2. For each element, compute which bucket it belongs to and insert it
3. Sort each bucket (typically with insertion sort)
4. Concatenate all buckets in order

### Code

```c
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
    
    // Put array elements in different buckets: O(n)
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
```

### Time Complexity Calculation

**Analysis:**
1. **Find min/max:** O(n)
2. **Create buckets:** O(n)
3. **Distribute elements:** O(n)
4. **Sort each bucket:** Depends on bucket sizes

**Best Case: O(n + k)**
- Elements uniformly distributed
- Each bucket has O(1) elements
- Sorting n buckets with 1 element each = O(n)
- **T(n) = O(n) + O(n) + O(n) = O(n)**

**Average Case: O(n + n²/k + k)**
- With n elements and k buckets
- Expected elements per bucket: n/k
- Sorting each bucket: O((n/k)²) with insertion sort
- Total sorting: k × O((n/k)²) = O(n²/k)
- **T(n) = O(n + n²/k + k)**
- When k = n: **T(n) = O(n)**

**Worst Case: O(n²)**
- All elements go to one bucket
- Reduces to insertion sort on n elements
- **T(n) = O(n) + O(n²) = O(n²)**

### Space Complexity: O(n + k)
- k buckets, each holding elements
- Total space proportional to n + k

### Summary Table

| Case | Time Complexity | Distribution |
|------|-----------------|--------------|
| Best | O(n + k) | Uniform, 1 element per bucket |
| Average | O(n + k) | Uniform distribution |
| Worst | O(n²) | All elements in one bucket |

---

## 6. Radix Sort

### Explanation

Radix Sort is a non-comparative sorting algorithm that sorts numbers digit by digit, starting from the least significant digit to the most significant digit.

**Key Idea:** Instead of comparing numbers directly, sort by each digit position using counting sort.

**How it works:**
1. Find the maximum number to determine number of digits
2. For each digit position (ones, tens, hundreds...):
   - Count occurrences of each digit (0-9)
   - Convert to cumulative positions
   - Place elements in correct positions
3. After processing all digits, array is sorted

### Code

```c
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
        
        // Store count of occurrences: O(n)
        for (int i = 0; i < n; i++) {
            count[(arr[i] / exp) % 10]++;
        }
        
        // Convert to cumulative count: O(10) = O(1)
        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }
        
        // Build output array: O(n)
        for (int i = n - 1; i >= 0; i--) {
            output[count[(arr[i] / exp) % 10] - 1] = arr[i];
            count[(arr[i] / exp) % 10]--;
        }
        
        // Copy back: O(n)
        for (int i = 0; i < n; i++) {
            arr[i] = output[i];
        }
        
        free(output);
    }
}
```

### Time Complexity Calculation

**Analysis:**

Let d = number of digits in maximum number

For each digit (d passes):
1. Count occurrences: O(n)
2. Cumulative count: O(10) = O(1)
3. Build output: O(n)
4. Copy back: O(n)

**Per pass:** O(n) + O(1) + O(n) + O(n) = O(n)

**Total:** d passes × O(n) = O(d × n)

**What is d?**
- If max value is M, then d = ⌈log₁₀(M+1)⌉
- For n numbers with max value n: d = O(log n)
- For numbers bounded by a constant: d = O(1)

**Common Formulation:**
```
T(n) = O(d × (n + b))
```
where:
- d = number of digits
- n = number of elements
- b = base (10 for decimal)

**All Cases: O(d × n)**
- Radix sort doesn't compare elements
- Always processes each digit of each number
- Performance depends on d, not input order

### Space Complexity: O(n + b)
- Output array: O(n)
- Count array: O(b) where b = 10 for decimal

### Summary Table

| Case | Time Complexity | Notes |
|------|-----------------|-------|
| All Cases | O(d × n) | d = number of digits in max value |

**For integers in range [1, n]:** O(n log n)
**For fixed-width integers (e.g., 32-bit):** O(n)

---

## Overall Comparison

| Algorithm | Best | Average | Worst | Space | Stable? |
|-----------|------|---------|-------|-------|---------|
| Bubble Sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) | Yes |
| Quick Sort | O(n log n) | O(n log n) | O(n²) | O(log n) | No |
| Bucket Sort | O(n + k) | O(n + k) | O(n²) | O(n + k) | Yes* |
| Radix Sort | O(d × n) | O(d × n) | O(d × n) | O(n + b) | Yes |

*Bucket sort is stable if the underlying sort is stable

---

## When to Use Each Algorithm

| Algorithm | Best Use Case |
|-----------|---------------|
| **Bubble Sort** | Educational purposes, detecting already-sorted arrays, very small datasets |
| **Insertion Sort** | Small arrays, nearly sorted data, online sorting |
| **Merge Sort** | Guaranteed O(n log n), external sorting, linked lists |
| **Quick Sort** | In-place sorting, cache efficiency, average case performance |
| **Bucket Sort** | Uniformly distributed data, floating point numbers |
| **Radix Sort** | Fixed-width integers, strings, when comparisons are expensive |
