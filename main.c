#include "include/utils.h"
#include "include/arrays.h"
#include "include/linked_lists.h"
#include "include/stacks.h"
#include "include/queues.h"
#include "include/sorting.h"
#include "include/searching.h"
#include "include/hash_tables.h"
#include "include/binary_trees.h"
#include "include/avl_trees.h"
#include "include/priority_queues.h"
#include "include/tries.h"
#include "include/graphs.h"

// Function to demonstrate array operations
void demonstrate_arrays() {
    printf("\n=== Array Operations ===\n");
    
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original array: ");
    print_array(arr, n);
    
    // Bubble sort
    bubble_sort(arr, n);
    printf("After bubble sort: ");
    print_array(arr, n);
    
    // Binary search
    int key = 25;
    int index = binary_search(arr, 0, n - 1, key);
    if (index != -1) {
        printf("Element %d found at index %d\n", key, index);
    } else {
        printf("Element %d not found\n", key);
    }
    
    // Prefix sum
    int prefix_sum[n];
    compute_prefix_sum(arr, n, prefix_sum);
    printf("Prefix sum array: ");
    print_array(prefix_sum, n);
    
    // Computing spans
    int spans[n];
    compute_spans(arr, n, spans);
    printf("Spans array: ");
    print_array(spans, n);
}

// Function to demonstrate linked list operations
void demonstrate_linked_lists() {
    printf("\n=== Linked List Operations ===\n");
    
    LinkedList *list = create_linked_list();
    
    insert_at_end(list, 10);
    insert_at_end(list, 20);
    insert_at_end(list, 30);
    insert_at_end(list, 40);
    
    printf("Linked list: ");
    print_linked_list(list);
    
    insert_at_beginning(list, 5);
    printf("After inserting at beginning: ");
    print_linked_list(list);
    
    delete_node(list, 20);
    printf("After deleting node 20: ");
    print_linked_list(list);
    
    printf("List size: %d\n", get_linked_list_size(list));
    
    free_linked_list(list);
}

// Function to demonstrate stack operations
void demonstrate_stacks() {
    printf("\n=== Stack Operations ===\n");
    
    ArrayStack *stack = create_array_stack(5);
    
    push_array_stack(stack, 10);
    push_array_stack(stack, 20);
    push_array_stack(stack, 30);
    
    printf("Stack: ");
    print_array_stack(stack);
    
    printf("Popped element: %d\n", pop_array_stack(stack));
    printf("After pop: ");
    print_array_stack(stack);
    
    printf("Is empty: %s\n", is_empty_array_stack(stack) ? "Yes" : "No");
    printf("Is full: %s\n", is_full_array_stack(stack) ? "Yes" : "No");
    
    free_array_stack(stack);
}

// Function to demonstrate queue operations
void demonstrate_queues() {
    printf("\n=== Queue Operations ===\n");
    
    ArrayQueue *queue = create_array_queue(5);
    
    enqueue_array_queue(queue, 10);
    enqueue_array_queue(queue, 20);
    enqueue_array_queue(queue, 30);
    
    printf("Queue: ");
    print_array_queue(queue);
    
    printf("Dequeued element: %d\n", dequeue_array_queue(queue));
    printf("After dequeue: ");
    print_array_queue(queue);
    
    printf("Is empty: %s\n", is_empty_array_queue(queue) ? "Yes" : "No");
    printf("Is full: %s\n", is_full_array_queue(queue) ? "Yes" : "No");
    
    free_array_queue(queue);
}

// Function to demonstrate sorting algorithms
void demonstrate_sorting() {
    printf("\n=== Sorting Algorithms ===\n");
    
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original array: ");
    print_array(arr, n);
    
    // Insertion sort
    int arr1[n];
    copy_array(arr, arr1, n);
    insertion_sort(arr1, n);
    printf("After insertion sort: ");
    print_array(arr1, n);
    
    // Merge sort
    int arr2[n];
    copy_array(arr, arr2, n);
    merge_sort(arr2, 0, n - 1);
    printf("After merge sort: ");
    print_array(arr2, n);
    
    // Quick sort
    int arr3[n];
    copy_array(arr, arr3, n);
    quick_sort(arr3, 0, n - 1);
    printf("After quick sort: ");
    print_array(arr3, n);
    
    // Heap sort
    int arr4[n];
    copy_array(arr, arr4, n);
    heap_sort(arr4, n);
    printf("After heap sort: ");
    print_array(arr4, n);
}

// Function to demonstrate searching algorithms
void demonstrate_searching() {
    printf("\n=== Searching Algorithms ===\n");
    
    int arr[] = {10, 20, 30, 40, 50, 60, 70};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Array: ");
    print_array(arr, n);
    
    int key = 40;
    int index = linear_search(arr, n, key);
    if (index != -1) {
        printf("Linear search: Element %d found at index %d\n", key, index);
    } else {
        printf("Linear search: Element %d not found\n", key);
    }
    
    index = binary_search(arr, 0, n - 1, key);
    if (index != -1) {
        printf("Binary search: Element %d found at index %d\n", key, index);
    } else {
        printf("Binary search: Element %d not found\n", key);
    }
}

// Function to demonstrate hash table operations
void demonstrate_hash_tables() {
    printf("\n=== Hash Table Operations ===\n");
    
    HashTable *ht = create_hash_table(10);
    
    insert_hash_table(ht, "apple", 10);
    insert_hash_table(ht, "banana", 20);
    insert_hash_table(ht, "cherry", 30);
    insert_hash_table(ht, "date", 40);
    
    printf("Hash table contents:\n");
    print_hash_table(ht);
    
    char *key = "banana";
    int value = search_hash_table(ht, key);
    if (value != -1) {
        printf("Value for key '%s': %d\n", key, value);
    } else {
        printf("Key '%s' not found\n", key);
    }
    
    delete_hash_table(ht, "cherry");
    printf("After deleting 'cherry':\n");
    print_hash_table(ht);
    
    free_hash_table(ht);
}

// Function to demonstrate binary tree operations
void demonstrate_binary_trees() {
    printf("\n=== Binary Tree Operations ===\n");
    
    BinaryTree *tree = create_binary_tree(1);
    insert_binary_tree(tree, 2);
    insert_binary_tree(tree, 3);
    insert_binary_tree(tree, 4);
    insert_binary_tree(tree, 5);
    insert_binary_tree(tree, 6);
    insert_binary_tree(tree, 7);
    
    printf("Binary tree (inorder): ");
    inorder_binary_tree(tree->root);
    printf("\n");
    
    printf("Binary tree (preorder): ");
    preorder_binary_tree(tree->root);
    printf("\n");
    
    printf("Binary tree (postorder): ");
    postorder_binary_tree(tree->root);
    printf("\n");
    
    printf("Binary tree level order: ");
    level_order_binary_tree(tree->root);
    printf("\n");
    
    printf("Tree size: %d\n", get_binary_tree_size(tree->root));
    printf("Tree height: %d\n", get_binary_tree_height(tree->root));
    
    free_binary_tree(tree->root);
    free(tree);
}

// Function to demonstrate AVL tree operations
void demonstrate_avl_trees() {
    printf("\n=== AVL Tree Operations ===\n");
    
    AVLTree *tree = create_avl_tree();
    
    insert_avl_tree(tree, 10);
    insert_avl_tree(tree, 20);
    insert_avl_tree(tree, 30);
    insert_avl_tree(tree, 40);
    insert_avl_tree(tree, 50);
    insert_avl_tree(tree, 25);
    
    printf("AVL tree (inorder): ");
    inorder_avl_tree(tree->root);
    printf("\n");
    
    printf("AVL tree level order: ");
    level_order_avl_tree(tree->root);
    printf("\n");
    
    printf("Tree size: %d\n", get_avl_tree_size(tree->root));
    printf("Tree height: %d\n", get_avl_tree_height(tree->root));
    
    free_avl_tree(tree->root);
    free(tree);
}

// Function to demonstrate priority queue operations
void demonstrate_priority_queues() {
    printf("\n=== Priority Queue Operations ===\n");
    
    MinHeap *heap = create_min_heap(10);
    
    insert_min_heap(heap, 10);
    insert_min_heap(heap, 20);
    insert_min_heap(heap, 15);
    insert_min_heap(heap, 30);
    insert_min_heap(heap, 25);
    
    printf("Min heap: ");
    print_min_heap(heap);
    
    printf("Extracted min: %d\n", extract_min_heap(heap));
    printf("After extraction: ");
    print_min_heap(heap);
    
    printf("Heap size: %d\n", get_min_heap_size(heap));
    printf("Min element: %d\n", get_min_heap_min(heap));
    
    free_min_heap(heap);
}

// Function to demonstrate trie operations
void demonstrate_tries() {
    printf("\n=== Trie Operations ===\n");
    
    Trie *trie = create_trie();
    
    insert_trie(trie, "apple");
    insert_trie(trie, "app");
    insert_trie(trie, "application");
    insert_trie(trie, "banana");
    insert_trie(trie, "band");
    insert_trie(trie, "bandwidth");
    
    printf("Trie contains 'apple': %s\n", search_trie(trie, "apple") ? "Yes" : "No");
    printf("Trie contains 'app': %s\n", search_trie(trie, "app") ? "Yes" : "No");
    printf("Trie contains 'orange': %s\n", search_trie(trie, "orange") ? "Yes" : "No");
    
    printf("Words with prefix 'app': ");
    print_words_with_prefix_trie(trie, "app");
    printf("\n");
    
    printf("All words in trie: ");
    print_all_words_trie(trie);
    printf("\n");
    
    printf("Total words in trie: %d\n", count_words_trie(trie));
    
    delete_trie(trie, "app");
    printf("After deleting 'app': ");
    print_all_words_trie(trie);
    printf("\n");
    
    free_trie(trie);
}

// Function to demonstrate graph operations
void demonstrate_graphs() {
    printf("\n=== Graph Operations ===\n");
    
    // Create an undirected graph
    Graph *graph = create_graph(5, false);
    
    add_edge(graph, 0, 1, 2);
    add_edge(graph, 0, 3, 1);
    add_edge(graph, 1, 2, 4);
    add_edge(graph, 1, 3, 3);
    add_edge(graph, 2, 4, 5);
    add_edge(graph, 3, 4, 2);
    
    printf("Undirected graph:\n");
    print_graph(graph);
    
    printf("BFS traversal starting from vertex 0: ");
    bfs(graph, 0);
    printf("\n");
    
    printf("DFS traversal (recursive) starting from vertex 0: ");
    dfs(graph, 0);
    printf("\n");
    
    printf("DFS traversal (iterative) starting from vertex 0: ");
    dfs_iterative(graph, 0);
    printf("\n");
    
    // Create a directed graph
    Graph *directed_graph = create_graph(4, true);
    
    add_edge(directed_graph, 0, 1, 2);
    add_edge(directed_graph, 0, 2, 3);
    add_edge(directed_graph, 1, 3, 1);
    add_edge(directed_graph, 2, 3, 4);
    
    printf("\nDirected graph:\n");
    print_graph(directed_graph);
    
    printf("Topological sort: ");
    int order[4];
    int order_size;
    topological_sort(directed_graph, order, &order_size);
    
    for (int i = 0; i < order_size; i++) {
        printf("%d ", order[i]);
    }
    printf("\n");
    
    // Test if graph is bipartite
    printf("Is bipartite (undirected graph): %s\n", 
           is_bipartite(graph, 0) ? "Yes" : "No");
    
    // Test if graph has a cycle
    printf("Has cycle (undirected graph): %s\n", 
           has_cycle_undirected(graph) ? "Yes" : "No");
    
    printf("Has cycle (directed graph): %s\n", 
           has_cycle_directed(directed_graph) ? "Yes" : "No");
    
    // Find MST using Kruskal's algorithm
    int mst_size;
    Edge *mst = kruskal_mst(graph, &mst_size);
    
    printf("\nKruskal's MST:\n");
    for (int i = 0; i < mst_size; i++) {
        printf("%d -- %d (w=%d)\n", mst[i].src, mst[i].dest, mst[i].weight);
    }
    free(mst);
    
    // Find MST using Prim's algorithm
    mst = prim_mst(graph, &mst_size);
    
    printf("\nPrim's MST:\n");
    for (int i = 0; i < mst_size; i++) {
        printf("%d -- %d (w=%d)\n", mst[i].src, mst[i].dest, mst[i].weight);
    }
    free(mst);
    
    // Find shortest paths using Dijkstra's algorithm
    printf("\nDijkstra's shortest paths from vertex 0:\n");
    int *distances = dijkstra(graph, 0, NULL);
    free(distances);
    
    // Find shortest paths using BFS (for unweighted graph)
    printf("\nBFS shortest paths from vertex 0:\n");
    distances = bfs_shortest_path(graph, 0, NULL);
    free(distances);
    
    free_graph(graph);
    free_graph(directed_graph);
}

int main() {
    printf("Data Structures and Algorithms Implementation Demo\n");
    printf("===============================================\n");
    
    demonstrate_arrays();
    demonstrate_linked_lists();
    demonstrate_stacks();
    demonstrate_queues();
    demonstrate_sorting();
    demonstrate_searching();
    demonstrate_hash_tables();
    demonstrate_binary_trees();
    demonstrate_avl_trees();
    demonstrate_priority_queues();
    demonstrate_tries();
    demonstrate_graphs();
    
    printf("\n===============================================\n");
    printf("Demo completed successfully!\n");
    
    return 0;
}