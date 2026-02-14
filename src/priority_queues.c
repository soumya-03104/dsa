#include "../include/priority_queues.h"

// Priority queue implementation using linked list

// Helper function to create a priority queue node
PQNode* create_pq_node(int data, int priority) {
    PQNode *new_node = (PQNode*)malloc(sizeof(PQNode));
    new_node->data = data;
    new_node->priority = priority;
    new_node->next = NULL;
    return new_node;
}

// Create a new priority queue
PriorityQueue* create_priority_queue() {
    PriorityQueue *pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->front = NULL;
    pq->rear = NULL;
    pq->size = 0;
    return pq;
}

// Free the memory used by a priority queue
void free_priority_queue(PriorityQueue *pq) {
    if (pq == NULL) return;
    
    PQNode *current = pq->front;
    while (current != NULL) {
        PQNode *temp = current;
        current = current->next;
        free(temp);
    }
    
    free(pq);
}

// Enqueue an element with priority into the priority queue
void enqueue_priority_queue(PriorityQueue *pq, int data, int priority) {
    PQNode *new_node = create_pq_node(data, priority);
    
    // If the queue is empty or the new node has higher priority than the front
    if (pq->front == NULL || priority < pq->front->priority) {
        new_node->next = pq->front;
        pq->front = new_node;
        
        if (pq->rear == NULL) {
            pq->rear = new_node;
        }
    } else {
        // Find the appropriate position to insert the new node
        PQNode *current = pq->front;
        while (current->next != NULL && current->next->priority <= priority) {
            current = current->next;
        }
        
        new_node->next = current->next;
        current->next = new_node;
        
        if (new_node->next == NULL) {
            pq->rear = new_node;
        }
    }
    
    pq->size++;
}

// Dequeue the element with the highest priority (lowest priority value)
int dequeue_priority_queue(PriorityQueue *pq) {
    if (pq == NULL || pq->front == NULL) {
        printf("Priority queue is empty\n");
        return -1;
    }
    
    PQNode *temp = pq->front;
    int data = temp->data;
    pq->front = pq->front->next;
    
    if (pq->front == NULL) {
        pq->rear = NULL;
    }
    
    free(temp);
    pq->size--;
    return data;
}

// Peek at the element with the highest priority (without removing it)
int peek_priority_queue(PriorityQueue *pq) {
    if (pq == NULL || pq->front == NULL) {
        printf("Priority queue is empty\n");
        return -1;
    }
    
    return pq->front->data;
}

// Check if the priority queue is empty
int is_empty_priority_queue(PriorityQueue *pq) {
    return pq == NULL || pq->front == NULL;
}

// Get the size of the priority queue
int size_priority_queue(PriorityQueue *pq) {
    return pq->size;
}

// Print the priority queue
void print_priority_queue(PriorityQueue *pq) {
    if (pq == NULL || pq->front == NULL) {
        printf("Priority Queue: Empty\n");
        return;
    }
    
    printf("Priority Queue [size=%d]:\n", pq->size);
    PQNode *current = pq->front;
    while (current != NULL) {
        printf("(%d, priority=%d) ", current->data, current->priority);
        current = current->next;
    }
    printf("\n");
}

// Update the priority of an element in the priority queue
void update_priority(PriorityQueue *pq, int data, int new_priority) {
    if (pq == NULL || pq->front == NULL) return;
    
    PQNode *current = pq->front;
    PQNode *prev = NULL;
    
    // Find the node with the given data
    while (current != NULL && current->data != data) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        printf("Element not found in priority queue\n");
        return;
    }
    
    // Remove the node
    if (prev == NULL) {
        pq->front = current->next;
    } else {
        prev->next = current->next;
    }
    
    if (current == pq->rear) {
        pq->rear = prev;
    }
    
    pq->size--;
    
    // Reinsert with new priority
    enqueue_priority_queue(pq, data, new_priority);
}

// Min-heap implementation

// Helper function to create a min-heap
MinHeap* create_min_heap(int capacity) {
    MinHeap *heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->array = (int*)malloc(capacity * sizeof(int));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

// Free the memory used by a min-heap
void free_min_heap(MinHeap *heap) {
    if (heap == NULL) return;
    free(heap->array);
    free(heap);
}

// Get the parent index of a node in the heap
int parent_heap(int i) {
    return (i - 1) / 2;
}

// Get the left child index of a node in the heap
int left_child_heap(int i) {
    return 2 * i + 1;
}

// Get the right child index of a node in the heap
int right_child_heap(int i) {
    return 2 * i + 2;
}

// Swap two elements in the heap
void swap_heap_elements(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify up to maintain heap property after insertion
void heapify_up(MinHeap *heap, int index) {
    while (index > 0 && heap->array[parent_heap(index)] > heap->array[index]) {
        swap_heap_elements(&heap->array[parent_heap(index)], &heap->array[index]);
        index = parent_heap(index);
    }
}

// Heapify down to maintain heap property after extraction
void heapify_down(MinHeap *heap, int index) {
    int smallest = index;
    int left = left_child_heap(index);
    int right = right_child_heap(index);
    
    if (left < heap->size && heap->array[left] < heap->array[smallest]) {
        smallest = left;
    }
    
    if (right < heap->size && heap->array[right] < heap->array[smallest]) {
        smallest = right;
    }
    
    if (smallest != index) {
        swap_heap_elements(&heap->array[index], &heap->array[smallest]);
        heapify_down(heap, smallest);
    }
}

// Insert an element into the min-heap
void insert_min_heap(MinHeap *heap, int value) {
    if (heap->size == heap->capacity) {
        printf("Heap is full\n");
        return;
    }
    
    heap->array[heap->size] = value;
    heapify_up(heap, heap->size);
    heap->size++;
}

// Extract the minimum element from the min-heap
int extract_min_heap(MinHeap *heap) {
    if (heap->size == 0) {
        printf("Heap is empty\n");
        return -1;
    }
    
    int min = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    heapify_down(heap, 0);
    
    return min;
}

// Peek at the minimum element (without removing it)
int peek_min_heap(MinHeap *heap) {
    if (heap->size == 0) {
        printf("Heap is empty\n");
        return -1;
    }
    
    return heap->array[0];
}

// Check if the min-heap is empty
int is_empty_min_heap(MinHeap *heap) {
    return heap->size == 0;
}

// Get the size of the min-heap
int size_min_heap(MinHeap *heap) {
    return heap->size;
}

// Print the min-heap
void print_min_heap(MinHeap *heap) {
    if (heap == NULL || heap->size == 0) {
        printf("Min Heap: Empty\n");
        return;
    }
    
    printf("Min Heap [size=%d, capacity=%d]:\n", heap->size, heap->capacity);
    for (int i = 0; i < heap->size; i++) {
        printf("%d ", heap->array[i]);
    }
    printf("\n");
}

// Heap sort implementation

// Build a max heap from an array
void build_max_heap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        max_heapify(arr, n, i);
    }
}

// Heapify a subtree rooted at index i in a max heap
void max_heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }
    
    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }
    
    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        max_heapify(arr, n, largest);
    }
}

// Build a min heap from an array for heap sort
void build_min_heap_sort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        min_heapify_sort(arr, n, i);
    }
}

// Heapify a subtree rooted at index i in a min heap for heap sort
void min_heapify_sort(int arr[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < n && arr[left] < arr[smallest]) {
        smallest = left;
    }
    
    if (right < n && arr[right] < arr[smallest]) {
        smallest = right;
    }
    
    if (smallest != i) {
        int temp = arr[i];
        arr[i] = arr[smallest];
        arr[smallest] = temp;
        min_heapify_sort(arr, n, smallest);
    }
}

// Heap sort using max heap (ascending order)
void heap_sort(int arr[], int n) {
    // Build max heap
    build_max_heap(arr, n);
    
    // Extract elements one by one
    for (int i = n - 1; i > 0; i--) {
        // Move current root to end
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        
        // Call max heapify on the reduced heap
        max_heapify(arr, i, 0);
    }
}

// Priority queue using min-heap implementation

// Create a priority queue using min-heap
PriorityQueueHeap* create_priority_queue_heap(int capacity) {
    PriorityQueueHeap *pqh = (PriorityQueueHeap*)malloc(sizeof(PriorityQueueHeap));
    pqh->heap = create_min_heap(capacity);
    return pqh;
}

// Free the memory used by a priority queue using min-heap
void free_priority_queue_heap(PriorityQueueHeap *pqh) {
    if (pqh == NULL) return;
    free_min_heap(pqh->heap);
    free(pqh);
}

// Enqueue an element with priority into the priority queue using min-heap
void enqueue_priority_queue_heap(PriorityQueueHeap *pqh, int data, int priority) {
    // Store data as (priority, data) pair
    // For simplicity, we'll just store priority as the value
    // In a real implementation, you might store a struct with both values
    insert_min_heap(pqh->heap, priority);
}

// Dequeue the element with the highest priority (lowest priority value)
int dequeue_priority_queue_heap(PriorityQueueHeap *pqh) {
    return extract_min_heap(pqh->heap);
}

// Peek at the element with the highest priority (without removing it)
int peek_priority_queue_heap(PriorityQueueHeap *pqh) {
    return peek_min_heap(pqh->heap);
}

// Check if the priority queue using min-heap is empty
int is_empty_priority_queue_heap(PriorityQueueHeap *pqh) {
    return is_empty_min_heap(pqh->heap);
}

// Get the size of the priority queue using min-heap
int size_priority_queue_heap(PriorityQueueHeap *pqh) {
    return size_min_heap(pqh->heap);
}

// Print the priority queue using min-heap
void print_priority_queue_heap(PriorityQueueHeap *pqh) {
    if (pqh == NULL || pqh->heap->size == 0) {
        printf("Priority Queue (Heap): Empty\n");
        return;
    }
    
    printf("Priority Queue (Heap) [size=%d]:\n", pqh->heap->size);
    for (int i = 0; i < pqh->heap->size; i++) {
        printf("%d ", pqh->heap->array[i]);
    }
    printf("\n");
}