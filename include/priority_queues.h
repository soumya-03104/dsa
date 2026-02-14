#ifndef PRIORITY_QUEUES_H
#define PRIORITY_QUEUES_H

#include <stdio.h>
#include <stdlib.h>

// Priority queue node structure
typedef struct PQNode {
    int data;
    int priority;
    struct PQNode *next;
} PQNode;

// Priority queue structure
typedef struct {
    PQNode *front;
    PQNode *rear;
    int size;
} PriorityQueue;

// Min-heap structure
typedef struct {
    int *array;
    int size;
    int capacity;
} MinHeap;

// Function prototypes for priority queue creation and manipulation
PriorityQueue* create_priority_queue();
void free_priority_queue(PriorityQueue *pq);
void enqueue_priority_queue(PriorityQueue *pq, int data, int priority);
int dequeue_priority_queue(PriorityQueue *pq);
int peek_priority_queue(PriorityQueue *pq);
int is_empty_priority_queue(PriorityQueue *pq);
int size_priority_queue(PriorityQueue *pq);
void print_priority_queue(PriorityQueue *pq);

// Priority queue helper functions
PQNode* create_pq_node(int data, int priority);
void update_priority(PriorityQueue *pq, int data, int new_priority);

// Function prototypes for min-heap creation and manipulation
MinHeap* create_min_heap(int capacity);
void free_min_heap(MinHeap *heap);
void insert_min_heap(MinHeap *heap, int value);
int extract_min_heap(MinHeap *heap);
int peek_min_heap(MinHeap *heap);
int is_empty_min_heap(MinHeap *heap);
int size_min_heap(MinHeap *heap);
void print_min_heap(MinHeap *heap);

// Min-heap helper functions
void heapify_up(MinHeap *heap, int index);
void heapify_down(MinHeap *heap, int index);
void swap_heap_elements(int *a, int *b);
int parent_heap(int i);
int left_child_heap(int i);
int right_child_heap(int i);

// Function prototypes for heap sort
void heap_sort(int arr[], int n);
void build_max_heap(int arr[], int n);
void max_heapify(int arr[], int n, int i);
void build_min_heap_sort(int arr[], int n);
void min_heapify_sort(int arr[], int n, int i);

// Function prototypes for priority queue using min-heap
typedef struct {
    MinHeap *heap;
} PriorityQueueHeap;

PriorityQueueHeap* create_priority_queue_heap(int capacity);
void free_priority_queue_heap(PriorityQueueHeap *pqh);
void enqueue_priority_queue_heap(PriorityQueueHeap *pqh, int data, int priority);
int dequeue_priority_queue_heap(PriorityQueueHeap *pqh);
int peek_priority_queue_heap(PriorityQueueHeap *pqh);
int is_empty_priority_queue_heap(PriorityQueueHeap *pqh);
int size_priority_queue_heap(PriorityQueueHeap *pqh);
void print_priority_queue_heap(PriorityQueueHeap *pqh);

#endif // PRIORITY_QUEUES_H