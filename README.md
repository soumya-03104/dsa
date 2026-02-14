# Data Structures and Algorithms Course Implementation

This project implements various data structures and algorithms covered in a comprehensive DSA course (Modules 2-11). The implementation is done in C language and includes detailed documentation and complexity analysis.

## Project Structure

```
DSA/
├── include/          # Header files
│   ├── utils.h      # Utility functions
│   ├── arrays.h     # Array-based data structures
│   ├── linked_lists.h # Linked list implementations
│   ├── stacks.h     # Stack implementations
│   ├── queues.h     # Queue implementations
│   ├── sorting.h    # Sorting algorithms
│   ├── searching.h  # Searching algorithms
│   ├── hash_tables.h # Hash table implementations
│   ├── binary_trees.h # Binary tree implementations
│   ├── avl_trees.h  # AVL tree implementations
│   ├── priority_queues.h # Priority queue implementations
│   ├── tries.h      # Trie implementations
│   └── graphs.h     # Graph implementations
├── src/             # Source files
│   ├── utils.c      # Utility functions
│   ├── arrays.c     # Array-based data structures
│   ├── linked_lists.c # Linked list implementations
│   ├── stacks.c     # Stack implementations
│   ├── queues.c     # Queue implementations
│   ├── sorting.c    # Sorting algorithms
│   ├── searching.c  # Searching algorithms
│   ├── hash_tables.c # Hash table implementations
│   ├── binary_trees.c # Binary tree implementations
│   ├── avl_trees.c  # AVL tree implementations
│   ├── priority_queues.c # Priority queue implementations
│   ├── tries.c      # Trie implementations
│   └── graphs.c     # Graph implementations
└── README.md        # This file
```

## Module 2: Algorithmic Efficiency and Asymptotic Analysis

### Concepts Implemented
- Algorithmic Efficiency (Experimental Measurement, Design Time Measurement)
- Counting Primitive Operations
- Asymptotic Analysis
- Big-Oh Notation (O)
- Relatives of Big-Oh (Omega Ω, Theta Θ)
- Prefix Sum Analysis
- Importance of Asymptotics
- C Programming Fundamentals (Pointers, Pass by Value vs Reference, Dynamic Memory Allocation, Memory Leak, File Handling)

### Techniques
- Basic C programs with loops and functions
- Arrays and structures in C
- Dynamic memory allocation for 1D arrays and array of structures

## Module 3: Data Structuring for Algorithm Efficiency and ADTs

### Data Structures Implemented
- Arrays (in memory representation)
- Linked Lists:
  - Singly Linked Lists
  - Circular Linked Lists
  - Doubly Linked Lists
  - Cycle Detection in Linked Lists
- ADTs (Abstract Data Types):
  - Stack:
    - Array-based Stack
    - Linked-List-based Stack
    - Stack Applications (Computing Spans)
  - Queue:
    - Array-based Queue
    - Linked-List-based Queue

### Techniques
- Linked List Operations (Insertion, Deletion, Traversal)
- Stack and Queue operations
- Abstract Data Type principles

## Module 4: Sorting and Searching

### Algorithms Implemented
- Insertion Sort:
  - Recursive Version
  - Iterative Version
  - Time Complexity Analysis (O(n²))
- Merge Sort:
  - Merge Operation
  - Time Complexity: O(n log n)
  - Space Complexity Analysis
- Linear Search (O(n))
- Binary Search (O(log n))

### Techniques
- Divide and Conquer approach
- Recursion analysis
- Merge operation for merging sorted arrays
- Comparison of sorting algorithms (Merge vs Insertion)
- Recursion vs Iteration

## Module 5: More Sorting

### Algorithms Implemented
- Quick Sort:
  - Partition scheme
  - Time Complexity: O(n log n) average, O(n²) worst case
  - Pivot Selection Techniques (First element, Last element, Random, Median-of-three)
- Bucket Sort (non-comparison based)
- Radix Sort (non-comparison based)

### Concepts
- Lower Bound on Comparison-Based Sorting
- Stability of Sorting
- Analysis of Comparison-Based Sorting Algorithms
- Sorting smaller lists optimization

## Module 6: Dictionaries, Hash Tables, and Binary Trees

### Data Structures Implemented
- Dictionary ADT
- Hash Tables:
  - Hash Tables with Linear Chaining
  - Open Addressing (Linear Probing, Double Hashing)
  - Hash Functions (Hash-Code Maps, Compression Maps)
- Binary Trees:
  - Full Binary Trees
  - Complete Binary Trees
  - Perfect Binary Trees

### Concepts
- Tree ADT
- Tree Traversals (Inorder, Preorder, Postorder)
- Building Binary Trees from Tree Traversals
- Hashing schemes and performance analysis
- Load factor and collision resolution

## Module 7: Binary Search Trees and AVL Trees

### Algorithms/Techniques
- BST Operations:
  - Search
  - Find Min, Max
  - Find Successor, Predecessor
  - Insertion
  - Deletion
  - BST Sort
- AVL Tree Balancing:
  - Single Rotations (Left, Right)
  - Double Rotations
  - Insertion with rotations
  - Deletion with rotations

### Concepts
- Binary Search Trees (BST) properties
- AVL Tree Structure and Height Balance
- Time Complexities of BST vs AVL Trees
- Benefits of AVL Trees (Guaranteed O(log n) operations)

## Module 8: Priority Queues and Tries

### Data Structures Implemented
- Priority Queue ADT
- Heap (Min-Heap):
  - Array representation
  - Heap property maintenance
  - Building a heap
- Tries:
  - Standard Tries
  - Compressed Tries
  - Suffix Trees
  - Suffix Tree Applications
  - Huffman Encoding Trie

### Algorithms
- Heap Operations:
  - Insertion (Bubble Up)
  - Deletion (Bubble Down / Heapify)
  - Building Heap (O(n))
  - Heap Sort (O(n log n))
- Huffman Encoding (File Compression)

### Concepts
- Priority Queue applications
- File compression using encoding tries
- Optimal compression with Huffman encoding
- Using Priority Queues to implement Huffman encoding

## Module 9: Graphs and Graph Traversals

### Data Structures Implemented
- Graph ADT
- Graph Representations:
  - Edge List
  - Adjacency List
  - Adjacency Matrix

### Algorithms
- Breadth-First Search (BFS):
  - BFS Tree
  - Time Complexity: O(V + E)
  - BFS Applications:
    - Finding Connected Components
    - Checking Bipartite Graphs
    - Shortest path in unweighted graphs

### Concepts
- Graph Terminology (Vertices, Edges, Directed, Undirected, Weighted, Unweighted)
- Graph Properties
- Connected Components
- Bipartite Graphs

## Module 10: Depth-First Search and MST in Weighted Graphs

### Algorithms
- Depth-First Search (DFS):
  - Iterative and Recursive implementations
  - Time Complexity: O(V + E)
  - DFS Applications:
    - Biconnectivity
    - Detecting cycles in directed graphs
    - Topological Ordering
    - Strongly Connected Components
- Kruskal's MST Algorithm:
  - Greedy approach
  - Sorting edges
  - Time Complexity: O(E log E)

### Concepts
- DFS Predecessor Subgraph
- DFS in Directed Graphs
- Topological Ordering
- Strongly Connected Components (SCC)
- Minimum Spanning Tree (MST)
- MST Properties
- Union-Find Data Structure (Disjoint Sets)

## Module 11: Prim's MST Algorithm and Single-Source Shortest Paths

### Algorithms
- Prim's MST Algorithm:
  - Building MST with priority queue
  - Time Complexity: O(E log V)
- Dijkstra's Single-Source Shortest Path (SSSP):
  - Greedy approach
  - Time Complexity: O(E log V)
  - Implementation with priority queue
- Bellman-Ford SSSP Algorithm:
  - Handles negative edge weights
  - Time Complexity: O(V × E)
  - Negative cycle detection

### Concepts
- Shortest Paths in Weighted Graphs
- Shortest Path Properties
- Dijkstra's Algorithm limitations (no negative weights)
- Single-Source Shortest Paths (SSSP)
- Brute Force approach to SSSP
- Dijkstra's Intuition and Illustration

## Complexity Analysis Summary

### Sorting Algorithms
| Algorithm | Time Complexity (Best) | Time Complexity (Average) | Time Complexity (Worst) | Space Complexity | Stable |
|-----------|-------------------------|---------------------------|-------------------------|------------------|--------|
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) | Yes |
| Quick Sort | O(n log n) | O(n log n) | O(n²) | O(log n) | No |
| Heap Sort | O(n log n) | O(n log n) | O(n log n) | O(1) | No |
| Bucket Sort | O(n + k) | O(n + k) | O(n²) | O(n + k) | Yes |
| Radix Sort | O(d(n + k)) | O(d(n + k)) | O(d(n + k)) | O(n + k) | Yes |

### Searching Algorithms
| Algorithm | Time Complexity | Space Complexity | Notes |
|-----------|-----------------|------------------|-------|
| Linear Search | O(n) | O(1) | Simple, works on unsorted data |
| Binary Search | O(log n) | O(1) | Requires sorted data |

### Graph Traversal
| Algorithm | Time Complexity | Space Complexity | Notes |
|-----------|-----------------|------------------|-------|
| BFS | O(V + E) | O(V) | Good for shortest path in unweighted graphs |
| DFS | O(V + E) | O(V) | Good for cycle detection, topological sort |

### Shortest Path Algorithms
| Algorithm | Time Complexity | Space Complexity | Notes |
|-----------|-----------------|------------------|-------|
| Dijkstra's | O(E log V) | O(V) | Non-negative weights |
| Bellman-Ford | O(V × E) | O(V) | Handles negative weights |
| BFS (unweighted) | O(V + E) | O(V) | For unweighted graphs |

### Minimum Spanning Tree
| Algorithm | Time Complexity | Space Complexity | Notes |
|-----------|-----------------|------------------|-------|
| Kruskal's | O(E log E) | O(V + E) | Uses Union-Find |
| Prim's | O(E log V) | O(V) | Uses Priority Queue |

### Tree Operations
| Operation | BST | AVL Tree |
|-----------|-----|----------|
| Search | O(h) | O(log n) |
| Insert | O(h) | O(log n) |
| Delete | O(h) | O(log n) |
| h (height) | O(n) worst case | O(log n) |

### Hash Table Operations
| Operation | Average Case | Worst Case | Notes |
|-----------|--------------|------------|-------|
| Search | O(1) | O(n) | Depends on hash function |
| Insert | O(1) | O(n) | Depends on hash function |
| Delete | O(1) | O(n) | Depends on hash function |

## Key Algorithms by Category
- **Sorting**: Insertion Sort, Merge Sort, Quick Sort, Bucket Sort, Radix Sort, Heap Sort
- **Searching**: Linear Search, Binary Search
- **Graph Traversal**: BFS, DFS
- **Shortest Paths**: Dijkstra's, Bellman-Ford
- **Minimum Spanning Tree**: Kruskal's, Prim's
- **Tree Operations**: BST Search/Insert/Delete, AVL Rotations
- **String/Data Compression**: Huffman Encoding

## Key Data Structures
- Arrays, Linked Lists, Stacks, Queues, Hash Tables, Binary Trees, BSTs, AVL Trees, Heaps, Tries, Graphs, Priority Queues

## Core Techniques
- Divide and Conquer, Greedy Algorithms, Dynamic Programming concepts, Recursion, Asymptotic Analysis, Hashing, Tree Traversals, Graph Traversals, Union-Find

## How to Use

Each data structure and algorithm is implemented in its own file with a corresponding header file. To use any implementation:

1. Include the appropriate header file
2. Link against the corresponding source file
3. Call the functions as documented in the header files

Example:
```c
#include "include/linked_lists.h"
#include "src/linked_lists.c"

int main() {
    LinkedList *list = create_linked_list();
    insert_at_end(list, 10);
    insert_at_end(list, 20);
    print_linked_list(list);
    free_linked_list(list);
    return 0;
}
```

## Compilation

To compile the entire project:
```bash
gcc -o dsa_program src/*.c -I include
```

To compile a specific module:
```bash
gcc -o sorting_demo src/sorting.c src/utils.c -I include
```

## License

This project is for educational purposes only.