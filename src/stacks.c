#include "../include/stacks.h"

// Array Stack Implementation
ArrayStack* create_array_stack(int capacity) {
    ArrayStack *stack = (ArrayStack*)malloc(sizeof(ArrayStack));
    stack->data = (int*)malloc(capacity * sizeof(int));
    stack->top = -1;
    stack->capacity = capacity;
    return stack;
}

int is_empty_array_stack(ArrayStack *stack) {
    return stack->top == -1;
}

int is_full_array_stack(ArrayStack *stack) {
    return stack->top == stack->capacity - 1;
}

void push_array_stack(ArrayStack *stack, int value) {
    if (is_full_array_stack(stack)) {
        printf("Error: Stack overflow\n");
        return;
    }
    stack->data[++stack->top] = value;
}

int pop_array_stack(ArrayStack *stack) {
    if (is_empty_array_stack(stack)) {
        printf("Error: Stack underflow\n");
        return -1;
    }
    return stack->data[stack->top--];
}

int peek_array_stack(ArrayStack *stack) {
    if (is_empty_array_stack(stack)) {
        printf("Error: Stack is empty\n");
        return -1;
    }
    return stack->data[stack->top];
}

int size_array_stack(ArrayStack *stack) {
    return stack->top + 1;
}

void print_array_stack(ArrayStack *stack) {
    if (is_empty_array_stack(stack)) {
        printf("Array Stack [size=0]: Empty\n");
        return;
    }
    
    printf("Array Stack [size=%d, capacity=%d]: ", stack->top + 1, stack->capacity);
    for (int i = 0; i <= stack->top; i++) {
        printf("%d", stack->data[i]);
        if (i < stack->top) {
            printf(", ");
        }
    }
    printf("\n");
}

void free_array_stack(ArrayStack *stack) {
    free(stack->data);
    free(stack);
}

// Linked List Stack Implementation
LinkedListStack* create_linked_list_stack() {
    LinkedListStack *stack = (LinkedListStack*)malloc(sizeof(LinkedListStack));
    stack->top = NULL;
    stack->size = 0;
    return stack;
}

int is_empty_linked_list_stack(LinkedListStack *stack) {
    return stack->top == NULL;
}

void push_linked_list_stack(LinkedListStack *stack, int value) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = stack->top;
    stack->top = new_node;
    stack->size++;
}

int pop_linked_list_stack(LinkedListStack *stack) {
    if (is_empty_linked_list_stack(stack)) {
        printf("Error: Stack underflow\n");
        return -1;
    }
    
    Node *temp = stack->top;
    int value = temp->data;
    stack->top = stack->top->next;
    free(temp);
    stack->size--;
    return value;
}

int peek_linked_list_stack(LinkedListStack *stack) {
    if (is_empty_linked_list_stack(stack)) {
        printf("Error: Stack is empty\n");
        return -1;
    }
    return stack->top->data;
}

int size_linked_list_stack(LinkedListStack *stack) {
    return stack->size;
}

void print_linked_list_stack(LinkedListStack *stack) {
    if (is_empty_linked_list_stack(stack)) {
        printf("Linked List Stack [size=0]: Empty\n");
        return;
    }
    
    Node *current = stack->top;
    printf("Linked List Stack [size=%d]: ", stack->size);
    
    while (current != NULL) {
        printf("%d", current->data);
        if (current->next != NULL) {
            printf(" -> ");
        }
        current = current->next;
    }
    printf("\n");
}

void free_linked_list_stack(LinkedListStack *stack) {
    Node *current = stack->top;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    free(stack);
}

// Span Calculator Implementation
SpanCalculator* create_span_calculator(int prices[], int size) {
    SpanCalculator *sc = (SpanCalculator*)malloc(sizeof(SpanCalculator));
    sc->prices = (int*)malloc(size * sizeof(int));
    sc->span = (int*)malloc(size * sizeof(int));
    sc->size = size;
    
    // Copy prices
    for (int i = 0; i < size; i++) {
        sc->prices[i] = prices[i];
    }
    
    return sc;
}

void compute_spans(SpanCalculator *sc) {
    if (sc->size == 0) return;
    
    // Create a stack to store indices
    ArrayStack *stack = create_array_stack(sc->size);
    
    // The span of the first day is always 1
    sc->span[0] = 1;
    push_array_stack(stack, 0);
    
    // Calculate spans for the rest of the days
    for (int i = 1; i < sc->size; i++) {
        // Pop elements from stack while stack is not empty and 
        // top of stack is smaller than current price
        while (!is_empty_array_stack(stack) && sc->prices[peek_array_stack(stack)] <= sc->prices[i]) {
            pop_array_stack(stack);
        }
        
        // If stack becomes empty, then current element is greater than all elements
        // before it, so span is i+1
        if (is_empty_array_stack(stack)) {
            sc->span[i] = i + 1;
        } else {
            // Otherwise, span is the difference between current index and the index
            // at the top of the stack
            sc->span[i] = i - peek_array_stack(stack);
        }
        
        // Push current index to stack
        push_array_stack(stack, i);
    }
    
    free_array_stack(stack);
}

int* get_spans(SpanCalculator *sc) {
    return sc->span;
}

void free_span_calculator(SpanCalculator *sc) {
    free(sc->prices);
    free(sc->span);
    free(sc);
}