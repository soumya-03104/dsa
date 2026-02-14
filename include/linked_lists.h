#ifndef LINKED_LISTS_H
#define LINKED_LISTS_H

#include <stdio.h>
#include <stdlib.h>

// Node structure for all linked list types
typedef struct Node {
    int data;
    struct Node *next;
    struct Node *prev; // For doubly linked lists
} Node;

// Singly Linked List Structure
typedef struct {
    Node *head;
    Node *tail;
    int size;
} SinglyLinkedList;

// Function prototypes for Singly Linked List
SinglyLinkedList* create_singly_linked_list();
Node* create_node(int data);
void insert_at_beginning_singly(SinglyLinkedList *list, int data);
void insert_at_end_singly(SinglyLinkedList *list, int data);
void insert_at_position_singly(SinglyLinkedList *list, int data, int position);
int delete_from_beginning_singly(SinglyLinkedList *list);
int delete_from_end_singly(SinglyLinkedList *list);
int delete_at_position_singly(SinglyLinkedList *list, int position);
int search_singly(SinglyLinkedList *list, int key);
void print_singly(SinglyLinkedList *list);
void free_singly_linked_list(SinglyLinkedList *list);

// Circular Linked List Structure
typedef struct {
    Node *head;
    Node *tail;
    int size;
} CircularLinkedList;

// Function prototypes for Circular Linked List
CircularLinkedList* create_circular_linked_list();
void insert_at_beginning_circular(CircularLinkedList *list, int data);
void insert_at_end_circular(CircularLinkedList *list, int data);
void insert_at_position_circular(CircularLinkedList *list, int data, int position);
int delete_from_beginning_circular(CircularLinkedList *list);
int delete_from_end_circular(CircularLinkedList *list);
int delete_at_position_circular(CircularLinkedList *list, int position);
int search_circular(CircularLinkedList *list, int key);
void print_circular(CircularLinkedList *list);
void free_circular_linked_list(CircularLinkedList *list);

// Doubly Linked List Structure
typedef struct {
    Node *head;
    Node *tail;
    int size;
} DoublyLinkedList;

// Function prototypes for Doubly Linked List
DoublyLinkedList* create_doubly_linked_list();
void insert_at_beginning_doubly(DoublyLinkedList *list, int data);
void insert_at_end_doubly(DoublyLinkedList *list, int data);
void insert_at_position_doubly(DoublyLinkedList *list, int data, int position);
int delete_from_beginning_doubly(DoublyLinkedList *list);
int delete_from_end_doubly(DoublyLinkedList *list);
int delete_at_position_doubly(DoublyLinkedList *list, int position);
int search_doubly(DoublyLinkedList *list, int key);
void print_doubly(DoublyLinkedList *list);
void free_doubly_linked_list(DoublyLinkedList *list);

// Cycle Detection Functions
int has_cycle_singly(SinglyLinkedList *list);
Node* find_cycle_start_singly(SinglyLinkedList *list);
void remove_cycle_singly(SinglyLinkedList *list);

#endif // LINKED_LISTS_H