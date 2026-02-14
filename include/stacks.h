#ifndef STACKS_H
#define STACKS_H

#include <stdio.h>
#include <stdlib.h>
#include "../include/linked_lists.h"

// Stack using Array Structure
typedef struct {
    int *data;
    int top;
    int capacity;
} ArrayStack;

// Function prototypes for Array Stack
ArrayStack* create_array_stack(int capacity);
int is_empty_array_stack(ArrayStack *stack);
int is_full_array_stack(ArrayStack *stack);
void push_array_stack(ArrayStack *stack, int value);
int pop_array_stack(ArrayStack *stack);
int peek_array_stack(ArrayStack *stack);
int size_array_stack(ArrayStack *stack);
void print_array_stack(ArrayStack *stack);
void free_array_stack(ArrayStack *stack);

// Stack using Singly Linked List Structure
typedef struct {
    Node *top;
    int size;
} LinkedListStack;

// Function prototypes for Linked List Stack
LinkedListStack* create_linked_list_stack();
int is_empty_linked_list_stack(LinkedListStack *stack);
void push_linked_list_stack(LinkedListStack *stack, int value);
int pop_linked_list_stack(LinkedListStack *stack);
int peek_linked_list_stack(LinkedListStack *stack);
int size_linked_list_stack(LinkedListStack *stack);
void print_linked_list_stack(LinkedListStack *stack);
void free_linked_list_stack(LinkedListStack *stack);

// Stack Applications: Computing Spans
typedef struct {
    int *span;
    int *prices;
    int size;
} SpanCalculator;

// Function prototypes for Span Calculator
SpanCalculator* create_span_calculator(int prices[], int size);
void compute_spans(SpanCalculator *sc);
int* get_spans(SpanCalculator *sc);
void free_span_calculator(SpanCalculator *sc);

#endif // STACKS_H