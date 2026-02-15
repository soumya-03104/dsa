# Algorithmic Efficiency: Theory & Examples

## Table of Contents
1. [Experimental vs Design Time Measurement](#1-experimental-vs-design-time-measurement)
2. [Counting Primitive Operations](#2-counting-primitive-operations)
3. [Asymptotic Analysis](#3-asymptotic-analysis)
4. [Big-Oh Notation (O)](#4-big-oh-notation-o)
5. [Relatives of Big-Oh (Ω, Θ)](#5-relatives-of-big-oh-ω-θ)
6. [Prefix Sum Analysis](#6-prefix-sum-analysis)
7. [Importance of Asymptotics](#7-importance-of-asymptotics)

---

## 1. Experimental vs Design Time Measurement

### Experimental Measurement

**What it is:** Running the algorithm and measuring actual execution time.

**Method:**
```c
#include <time.h>

void measure_time() {
    clock_t start = clock();
    
    // Run algorithm here
    bubble_sort(arr, n);
    
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time: %f seconds\n", time_taken);
}
```

**Advantages:**
- Reflects actual performance on specific hardware
- Easy to implement
- Accounts for all factors (cache, compiler optimizations)

**Disadvantages:**
- Hardware-dependent results
- Depends on input data characteristics
- Cannot predict performance for different input sizes
- Requires implementation before measurement

**Example Results:**
| Input Size (n) | Bubble Sort (ms) | Quick Sort (ms) |
|----------------|------------------|-----------------|
| 1,000 | 5 | 0.2 |
| 10,000 | 520 | 3 |
| 100,000 | 52,000 | 35 |

---

### Design Time Measurement (Theoretical Analysis)

**What it is:** Analyzing the algorithm mathematically before implementation.

**Method:** Count operations, derive mathematical formula for running time.

**Advantages:**
- Hardware-independent
- Can compare algorithms before coding
- Predicts performance for any input size
- Identifies bottlenecks in algorithm design

**Disadvantages:**
- May miss practical considerations (cache, constants)
- Abstract analysis can be complex
- Real performance may differ due to optimizations

**Comparison:**

| Aspect | Experimental | Design Time |
|--------|--------------|-------------|
| When | After coding | Before coding |
| Hardware | Dependent | Independent |
| Precision | Exact for tested cases | Approximate for all cases |
| Purpose | Validate performance | Guide algorithm selection |

---

## 2. Counting Primitive Operations

### What are Primitive Operations?

Primitive operations are basic computations that take constant time:

| Operation | Example | Time |
|-----------|---------|------|
| Arithmetic | `a + b`, `x * y`, `i++` | O(1) |
| Assignment | `x = 5`, `arr[i] = val` | O(1) |
| Comparison | `a < b`, `x == y` | O(1) |
| Array access | `arr[i]` | O(1) |
| Function call overhead | Calling a function | O(1) |
| Return | `return x` | O(1) |

### Example: Counting in Linear Search

```c
int linear_search(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {        // Assignment: 1, Comparison: n+1, Increment: n
        if (arr[i] == target) {           // Comparison: n
            return i;                      // Return: 1 (best case)
        }
    }
    return -1;                             // Return: 1
}
```

**Best Case:** Target at index 0
- Loop init: 1
- Loop condition: 1
- Array access: 1
- Comparison: 1
- Return: 1
- **Total: 5 operations (constant)**

**Worst Case:** Target not found
- Loop init: 1
- Loop condition: n + 1
- Loop increment: n
- Array access: n
- Comparison: n
- Return: 1
- **Total: 4n + 3 operations = O(n)**

### Example: Counting in Nested Loops

```c
void print_pairs(int n) {
    for (int i = 0; i < n; i++) {         // Outer: n iterations
        for (int j = 0; j < n; j++) {     // Inner: n iterations per outer
            printf("(%d, %d)\n", i, j);   // Print: 1 operation
        }
    }
}
```

**Count:**
- Outer loop init: 1
- Outer loop condition: n + 1
- Inner loop init: n
- Inner loop condition: n(n + 1)
- Inner loop increment: n²
- Print: n²
- **Total: ≈ 2n² + 2n + 2 = O(n²)**

### Simplification Rule

We simplify by:
1. **Ignoring constants:** 5n → n
2. **Keeping dominant term:** n² + n → n²
3. **Ignoring lower-order terms:** n² + 100n + 500 → n²

---

## 3. Asymptotic Analysis

### Definition

Asymptotic analysis describes algorithm behavior as input size approaches infinity.

**Key Question:** "How does runtime grow as n → ∞?"

### Why "Asymptotic"?

We care about the **growth rate**, not exact running time:

```
Function A: T(n) = 100n
Function B: T(n) = n²

At n = 10:     A = 1000,  B = 100      (B wins)
At n = 100:    A = 10000, B = 10000    (tied)
At n = 1000:   A = 100000, B = 1000000 (A wins)
```

As n grows large, the n² term dominates regardless of constants.

### Growth Rate Hierarchy

From fastest to slowest growth:

```
O(1)      <  O(log n)  <  O(√n)  <  O(n)  <  O(n log n)  <  O(n²)  <  O(n³)  <  O(2ⁿ)  <  O(n!)
Constant    Logarithm   Sqrt     Linear   Linearithmic   Quad     Cubic    Exp      Factorial
```

**Visual comparison:**

| n | O(1) | O(log n) | O(n) | O(n log n) | O(n²) | O(2ⁿ) |
|---|------|----------|------|------------|-------|-------|
| 10 | 1 | 3 | 10 | 33 | 100 | 1,024 |
| 100 | 1 | 7 | 100 | 664 | 10,000 | 10³⁰ |
| 1,000 | 1 | 10 | 1,000 | 9,966 | 1,000,000 | 10³⁰¹ |
| 1,000,000 | 1 | 20 | 1,000,000 | 20M | 10¹² | ∞ |

### Formal Definition

A function f(n) is O(g(n)) if there exist positive constants c and n₀ such that:

```
f(n) ≤ c · g(n)  for all n ≥ n₀
```

---

## 4. Big-Oh Notation (O)

### Definition (Upper Bound)

f(n) = O(g(n)) means f(n) grows **no faster than** g(n).

**Formal:** f(n) ∈ O(g(n)) if ∃ c > 0, n₀ > 0 such that f(n) ≤ c·g(n) for all n ≥ n₀

### How to Prove Big-Oh

**Example:** Prove 3n² + 2n + 1 is O(n²)

```
We need to find c and n₀ such that:
3n² + 2n + 1 ≤ c·n²  for all n ≥ n₀

For n ≥ 1:
3n² + 2n + 1 ≤ 3n² + 2n² + n² = 6n²

So c = 6, n₀ = 1
Therefore: 3n² + 2n + 1 ∈ O(n²)
```

### Common Examples

```c
// O(1) - Constant
int get_first(int arr[]) {
    return arr[0];
}

// O(log n) - Logarithmic (binary search)
int binary_search(int arr[], int n, int target) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// O(n) - Linear
int find_max(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) max = arr[i];
    }
    return max;
}

// O(n log n) - Linearithmic (merge sort)
void merge_sort(int arr[], int left, int right);

// O(n²) - Quadratic (bubble sort)
void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// O(2ⁿ) - Exponential (recursive Fibonacci)
int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}
```

### Rules for Big-Oh

1. **Drop constants:** O(3n) = O(n)
2. **Drop lower-order terms:** O(n² + n) = O(n²)
3. **Multiplication:** Nested loops multiply
4. **Addition:** Sequential statements add
5. **Logarithm base doesn't matter:** O(log₂n) = O(log₁₀n) = O(log n)

---

## 5. Relatives of Big-Oh (Ω, Θ)

### Big-Omega (Ω) - Lower Bound

f(n) = Ω(g(n)) means f(n) grows **at least as fast as** g(n).

**Formal:** f(n) ∈ Ω(g(n)) if ∃ c > 0, n₀ > 0 such that f(n) ≥ c·g(n) for all n ≥ n₀

**Meaning:** "Best case is at least this bad"

**Example:**
```c
// Any comparison-based sorting is Ω(n log n)
// Because you must compare at least n log n pairs

void comparison_sort(int arr[], int n) {
    // Best case: Ω(n log n) - cannot do better with comparisons
    // Worst case: O(n²) for simple algorithms
}
```

**Example proof:** Prove 3n² + 2n ∈ Ω(n²)
```
For n ≥ 1:
3n² + 2n ≥ 3n² ≥ n²

So c = 1, n₀ = 1
Therefore: 3n² + 2n ∈ Ω(n²)
```

### Big-Theta (Θ) - Tight Bound

f(n) = Θ(g(n)) means f(n) grows **exactly as fast as** g(n).

**Formal:** f(n) ∈ Θ(g(n)) if f(n) ∈ O(g(n)) AND f(n) ∈ Ω(g(n))

**Meaning:** "Upper and lower bound are the same"

**Example:**
```c
// Linear search worst case
int linear_search(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) return i;
    }
    return -1;
}
// Worst case: Θ(n) - always checks all n elements
```

### Summary Comparison

| Notation | Name | Meaning | Use Case |
|----------|------|---------|----------|
| O(g(n)) | Big-Oh | f(n) ≤ c·g(n) | Worst case upper bound |
| Ω(g(n)) | Big-Omega | f(n) ≥ c·g(n) | Best case lower bound |
| Θ(g(n)) | Big-Theta | f(n) = c·g(n) | Exact bound (when O = Ω) |

### Visual Representation

```
        Ω(g(n))           Θ(g(n))           O(g(n))
      Lower bound        Tight bound       Upper bound
           ↓                  ↓                 ↓
    ─────────────────────────────────────────────────→
         f(n)              f(n)               f(n)
      grows at            grows              grows at
      least as            exactly            most as
      fast as g           as g               fast as g
```

### Practical Example: Quick Sort

```c
void quick_sort(int arr[], int low, int high) {
    // Best case: Ω(n log n) - balanced partitions
    // Average case: Θ(n log n) - random partitions
    // Worst case: O(n²) - unbalanced partitions
}
```

---

## 6. Prefix Sum Analysis

### What is Prefix Sum?

Prefix sum (cumulative sum) precomputes running totals for O(1) range queries.

**Definition:**
```
prefix[0] = arr[0]
prefix[i] = prefix[i-1] + arr[i]  for i > 0
```

### Building Prefix Sum Array

```c
void build_prefix_sum(int arr[], int prefix[], int n) {
    prefix[0] = arr[0];
    for (int i = 1; i < n; i++) {
        prefix[i] = prefix[i - 1] + arr[i];
    }
}
// Time: O(n)
```

### Range Sum Query

Without prefix sum:
```c
int range_sum(int arr[], int left, int right) {
    int sum = 0;
    for (int i = left; i <= right; i++) {
        sum += arr[i];
    }
    return sum;
}
// Time: O(n) per query
```

With prefix sum:
```c
int range_sum_prefix(int prefix[], int left, int right) {
    if (left == 0) return prefix[right];
    return prefix[right] - prefix[left - 1];
}
// Time: O(1) per query
```

### Complexity Analysis

| Operation | Without Prefix Sum | With Prefix Sum |
|-----------|-------------------|-----------------|
| Preprocessing | O(1) | O(n) |
| Single query | O(n) | O(1) |
| k queries | O(k × n) | O(n + k) |

**When k queries are needed:**
- Naive: O(kn)
- Prefix sum: O(n + k)
- **Savings:** O(kn) → O(n + k)

### Example

```
Array:     [2,  4,  1,  5,  3]
Prefix:    [2,  6,  7, 12, 15]
            ↑   ↑   ↑   ↑   ↑
           idx 0  1   2   3   4

Query: Sum from index 1 to 3
Method 1 (naive): arr[1] + arr[2] + arr[3] = 4 + 1 + 5 = 10
Method 2 (prefix): prefix[3] - prefix[0] = 12 - 2 = 10
```

### 2D Prefix Sum

For matrix sum queries:

```c
void build_2d_prefix(int matrix[][COLS], int prefix[][COLS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            prefix[i][j] = matrix[i][j];
            if (i > 0) prefix[i][j] += prefix[i-1][j];
            if (j > 0) prefix[i][j] += prefix[i][j-1];
            if (i > 0 && j > 0) prefix[i][j] -= prefix[i-1][j-1];
        }
    }
}
// Time: O(n × m)

int range_sum_2d(int prefix[][COLS], int r1, int c1, int r2, int c2) {
    int sum = prefix[r2][c2];
    if (r1 > 0) sum -= prefix[r1-1][c2];
    if (c1 > 0) sum -= prefix[r2][c1-1];
    if (r1 > 0 && c1 > 0) sum += prefix[r1-1][c1-1];
    return sum;
}
// Time: O(1)
```

---

## 7. Importance of Asymptotics

### Why Asymptotic Analysis Matters

#### 1. Algorithm Comparison

**Scenario:** Choose between Algorithm A (100n operations) and Algorithm B (n² operations)

| n | A (100n) | B (n²) | Better |
|---|----------|--------|--------|
| 10 | 1,000 | 100 | B |
| 100 | 10,000 | 10,000 | Tie |
| 1,000 | 100,000 | 1,000,000 | A |
| 1,000,000 | 100M | 10¹² | A |

**Asymptotic analysis predicts:** For large n, A (O(n)) beats B (O(n²))

#### 2. Scalability Prediction

```c
// Algorithm with O(n²) takes 1 second for n = 1000
// How long for n = 1,000,000?

Time ratio = (10⁶)² / (10³)² = 10¹² / 10⁶ = 10⁶

// Answer: 1 million seconds ≈ 11.5 days
```

#### 3. Hardware-Independent

Asymptotic analysis works regardless of:
- CPU speed
- Memory speed
- Programming language
- Compiler optimizations

#### 4. Design Decision Making

```
Problem: Sort 1 billion records
Options:
  - Bubble sort: O(n²) = 10¹⁸ operations → ~31 years
  - Merge sort: O(n log n) = 3×10¹⁰ operations → ~30 seconds
  - Quick sort: O(n log n) average → ~20 seconds
```

### When Asymptotics Mislead

#### 1. Small Input Sizes

```
For n < 50, insertion sort O(n²) may beat quick sort O(n log n)
due to lower constant factors and better cache locality.
```

#### 2. Hidden Constants

```
O(n) with constant 10⁶ vs O(n²) with constant 1
For n = 100: 10⁸ vs 10⁴ → O(n²) wins
```

#### 3. Cache Effects

```
O(n log n) algorithm with poor cache behavior
may be slower than
O(n²) algorithm with excellent cache behavior
for practical input sizes.
```

### Best Practices

| Scenario | Approach |
|----------|----------|
| Algorithm design | Use asymptotic analysis |
| Implementation selection | Consider constants, cache, real data |
| Small inputs | Test empirically |
| Large inputs | Trust asymptotics |
| Critical systems | Combine both approaches |

### Real-World Example

```c
// Python list sort uses Timsort
// O(n log n) worst case
// O(n) best case (for nearly sorted data)

// Why not always use quick sort O(n log n)?
// 1. Timsort is stable
// 2. Better cache performance
// 3. Handles real-world (partially sorted) data better
// 4. Predictable performance (no O(n²) worst case)
```

---

## Summary

| Concept | Key Takeaway |
|---------|--------------|
| Experimental Measurement | Actual runtime, hardware-dependent |
| Design Time Measurement | Theoretical analysis, hardware-independent |
| Primitive Operations | Basic O(1) operations to count |
| Asymptotic Analysis | Growth rate as n → ∞ |
| Big-Oh (O) | Upper bound on growth |
| Big-Omega (Ω) | Lower bound on growth |
| Big-Theta (Θ) | Exact bound (tight) |
| Prefix Sum | Trade O(n) preprocessing for O(1) queries |
| Importance | Predicts scalability, guides design |

**Golden Rule:** Use asymptotic analysis for algorithm selection, but validate with experimental measurement for critical applications.