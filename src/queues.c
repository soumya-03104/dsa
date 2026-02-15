#include "../include/queues.h"

// Array Queue Implementation
ArrayQueue* create_array_queue(int capacity) {
    ArrayQueue *queue = (ArrayQueue*)malloc(sizeof(ArrayQueue));
    queue->data = (int*)malloc(capacity * sizeof(int));
    queue->front = 0;
    queue->rear = -1;
    queue->capacity = capacity;
    queue->size = 0;
    return queue;
}

int is_empty_array_queue(ArrayQueue *queue) {
    return queue->size == 0;
}

int is_full_array_queue(ArrayQueue *queue) {
    return queue->size == queue->capacity;
}

void enqueue_array_queue(ArrayQueue *queue, int value) {
    if (is_full_array_queue(queue)) {
        printf("Error: Queue overflow\n");
        return;
    }
    
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->data[queue->rear] = value;
    queue->size++;
}

int dequeue_array_queue(ArrayQueue *queue) {
    if (is_empty_array_queue(queue)) {
        printf("Error: Queue underflow\n");
        return -1;
    }
    
    int value = queue->data[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    
    // Reset front and rear if queue becomes empty
    if (queue->size == 0) {
        queue->front = 0;
        queue->rear = -1;
    }
    
    return value;
}

int peek_array_queue(ArrayQueue *queue) {
    if (is_empty_array_queue(queue)) {
        printf("Error: Queue is empty\n");
        return -1;
    }
    return queue->data[queue->front];
}

int size_array_queue(ArrayQueue *queue) {
    return queue->size;
}

void print_array_queue(ArrayQueue *queue) {
    if (is_empty_array_queue(queue)) {
        printf("Array Queue [size=0, capacity=%d]: Empty\n", queue->capacity);
        return;
    }
    
    printf("Array Queue [size=%d, capacity=%d]: ", queue->size, queue->capacity);
    
    int i = queue->front;
    for (int count = 0; count < queue->size; count++) {
        printf("%d", queue->data[i]);
        if (count < queue->size - 1) {
            printf(", ");
        }
        // maintains circular buffer while accessing / printing
        i = (i + 1) % queue->capacity;
    }
    printf("\n");
}

void free_array_queue(ArrayQueue *queue) {
    free(queue->data);
    free(queue);
}

// Circular Queue Implementation
CircularQueue* create_circular_queue(int capacity) {
    CircularQueue *queue = (CircularQueue*)malloc(sizeof(CircularQueue));
    queue->data = (int*)malloc(capacity * sizeof(int));
    queue->front = -1;
    queue->rear = -1;
    queue->capacity = capacity;
    queue->size = 0;
    return queue;
}

int is_empty_circular_queue(CircularQueue *queue) {
    return queue->front == -1;
}

int is_full_circular_queue(CircularQueue *queue) {
    return (queue->rear + 1) % queue->capacity == queue->front;
}

void enqueue_circular_queue(CircularQueue *queue, int value) {
    if (is_full_circular_queue(queue)) {
        printf("Error: Queue overflow\n");
        return;
    }
    
    if (is_empty_circular_queue(queue)) {
        queue->front = 0;
    }
    
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->data[queue->rear] = value;
    queue->size++;
}

int dequeue_circular_queue(CircularQueue *queue) {
    if (is_empty_circular_queue(queue)) {
        printf("Error: Queue underflow\n");
        return -1;
    }
    
    int value = queue->data[queue->front];
    
    if (queue->front == queue->rear) {
        // Only one element in queue
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % queue->capacity;
    }
    
    queue->size--;
    return value;
}

int peek_circular_queue(CircularQueue *queue) {
    if (is_empty_circular_queue(queue)) {
        printf("Error: Queue is empty\n");
        return -1;
    }
    return queue->data[queue->front];
}

int size_circular_queue(CircularQueue *queue) {
    return queue->size;
}

void print_circular_queue(CircularQueue *queue) {
    if (is_empty_circular_queue(queue)) {
        printf("Circular Queue [size=0, capacity=%d]: Empty\n", queue->capacity);
        return;
    }
    
    printf("Circular Queue [size=%d, capacity=%d]: ", queue->size, queue->capacity);
    
    int i = queue->front;
    for (int count = 0; count < queue->size; count++) {
        printf("%d", queue->data[i]);
        if (count < queue->size - 1) {
            printf(", ");
        }
        i = (i + 1) % queue->capacity;
    }
    printf("\n");
}

void free_circular_queue(CircularQueue *queue) {
    free(queue->data);
    free(queue);
}

// Linked List Queue Implementation
LinkedListQueue* create_linked_list_queue() {
    LinkedListQueue *queue = (LinkedListQueue*)malloc(sizeof(LinkedListQueue));
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    return queue;
}

int is_empty_linked_list_queue(LinkedListQueue *queue) {
    return queue->front == NULL;
}

void enqueue_linked_list_queue(LinkedListQueue *queue, int value) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;
    
    if (is_empty_linked_list_queue(queue)) {
        queue->front = new_node;
        queue->rear = new_node;
    } else {
        queue->rear->next = new_node;
        queue->rear = new_node;
    }
    queue->size++;
}

int dequeue_linked_list_queue(LinkedListQueue *queue) {
    if (is_empty_linked_list_queue(queue)) {
        printf("Error: Queue underflow\n");
        return -1;
    }
    
    Node *temp = queue->front;
    int value = temp->data;
    
    if (queue->front == queue->rear) {
        queue->front = NULL;
        queue->rear = NULL;
    } else {
        queue->front = queue->front->next;
    }
    
    free(temp);
    queue->size--;
    return value;
}

int peek_linked_list_queue(LinkedListQueue *queue) {
    if (is_empty_linked_list_queue(queue)) {
        printf("Error: Queue is empty\n");
        return -1;
    }
    return queue->front->data;
}

int size_linked_list_queue(LinkedListQueue *queue) {
    return queue->size;
}

void print_linked_list_queue(LinkedListQueue *queue) {
    if (is_empty_linked_list_queue(queue)) {
        printf("Linked List Queue [size=0]: Empty\n");
        return;
    }
    
    Node *current = queue->front;
    printf("Linked List Queue [size=%d]: ", queue->size);
    
    while (current != NULL) {
        printf("%d", current->data);
        if (current->next != NULL) {
            printf(" -> ");
        }
        current = current->next;
    }
    printf("\n");
}

void free_linked_list_queue(LinkedListQueue *queue) {
    Node *current = queue->front;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    free(queue);
}