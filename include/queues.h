#ifndef QUEUES_H
#define QUEUES_H

#include <stdio.h>
#include <stdlib.h>
#include "../include/linked_lists.h"

// Queue using Array Structure
typedef struct {
    int *data;
    int front;
    int rear;
    int capacity;
    int size;
} ArrayQueue;

// Function prototypes for Array Queue
ArrayQueue* create_array_queue(int capacity);
int is_empty_array_queue(ArrayQueue *queue);
int is_full_array_queue(ArrayQueue *queue);
void enqueue_array_queue(ArrayQueue *queue, int value);
int dequeue_array_queue(ArrayQueue *queue);
int peek_array_queue(ArrayQueue *queue);
int size_array_queue(ArrayQueue *queue);
void print_array_queue(ArrayQueue *queue);
void free_array_queue(ArrayQueue *queue);

// Circular Queue using Array Structure
typedef struct {
    int *data;
    int front;
    int rear;
    int capacity;
    int size;
} CircularQueue;

// Function prototypes for Circular Queue
CircularQueue* create_circular_queue(int capacity);
int is_empty_circular_queue(CircularQueue *queue);
int is_full_circular_queue(CircularQueue *queue);
void enqueue_circular_queue(CircularQueue *queue, int value);
int dequeue_circular_queue(CircularQueue *queue);
int peek_circular_queue(CircularQueue *queue);
int size_circular_queue(CircularQueue *queue);
void print_circular_queue(CircularQueue *queue);
void free_circular_queue(CircularQueue *queue);

// Queue using Singly Linked List Structure
typedef struct {
    Node *front;
    Node *rear;
    int size;
} LinkedListQueue;

// Function prototypes for Linked List Queue
LinkedListQueue* create_linked_list_queue();
int is_empty_linked_list_queue(LinkedListQueue *queue);
void enqueue_linked_list_queue(LinkedListQueue *queue, int value);
int dequeue_linked_list_queue(LinkedListQueue *queue);
int peek_linked_list_queue(LinkedListQueue *queue);
int size_linked_list_queue(LinkedListQueue *queue);
void print_linked_list_queue(LinkedListQueue *queue);
void free_linked_list_queue(LinkedListQueue *queue);

#endif // QUEUES_H