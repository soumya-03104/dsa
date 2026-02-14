#include "../include/linked_lists.h"

// Helper function to create a new node
Node* create_node(int data) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;
    return new_node;
}

// Singly Linked List Implementation
SinglyLinkedList* create_singly_linked_list() {
    SinglyLinkedList *list = (SinglyLinkedList*)malloc(sizeof(SinglyLinkedList));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void insert_at_beginning_singly(SinglyLinkedList *list, int data) {
    Node *new_node = create_node(data);
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        new_node->next = list->head;
        list->head = new_node;
    }
    list->size++;
}

void insert_at_end_singly(SinglyLinkedList *list, int data) {
    Node *new_node = create_node(data);
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}

void insert_at_position_singly(SinglyLinkedList *list, int data, int position) {
    if (position < 0 || position > list->size) {
        printf("Error: Invalid position\n");
        return;
    }
    
    if (position == 0) {
        insert_at_beginning_singly(list, data);
    } else if (position == list->size) {
        insert_at_end_singly(list, data);
    } else {
        Node *new_node = create_node(data);
        Node *current = list->head;
        
        for (int i = 0; i < position - 1; i++) {
            current = current->next;
        }
        
        new_node->next = current->next;
        current->next = new_node;
        list->size++;
    }
}

int delete_from_beginning_singly(SinglyLinkedList *list) {
    if (list->head == NULL) {
        printf("Error: List is empty\n");
        return -1;
    }
    
    Node *temp = list->head;
    int data = temp->data;
    
    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->head = list->head->next;
    }
    
    free(temp);
    list->size--;
    return data;
}

int delete_from_end_singly(SinglyLinkedList *list) {
    if (list->head == NULL) {
        printf("Error: List is empty\n");
        return -1;
    }
    
    Node *temp = list->tail;
    int data = temp->data;
    
    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        Node *current = list->head;
        while (current->next != list->tail) {
            current = current->next;
        }
        current->next = NULL;
        list->tail = current;
    }
    
    free(temp);
    list->size--;
    return data;
}

int delete_at_position_singly(SinglyLinkedList *list, int position) {
    if (position < 0 || position >= list->size) {
        printf("Error: Invalid position\n");
        return -1;
    }
    
    if (position == 0) {
        return delete_from_beginning_singly(list);
    } else if (position == list->size - 1) {
        return delete_from_end_singly(list);
    } else {
        Node *current = list->head;
        for (int i = 0; i < position - 1; i++) {
            current = current->next;
        }
        
        Node *temp = current->next;
        int data = temp->data;
        current->next = temp->next;
        free(temp);
        list->size--;
        return data;
    }
}

int search_singly(SinglyLinkedList *list, int key) {
    Node *current = list->head;
    int position = 0;
    
    while (current != NULL) {
        if (current->data == key) {
            return position;
        }
        current = current->next;
        position++;
    }
    
    return -1;
}

void print_singly(SinglyLinkedList *list) {
    Node *current = list->head;
    printf("Singly Linked List [size=%d]: ", list->size);
    
    while (current != NULL) {
        printf("%d", current->data);
        if (current->next != NULL) {
            printf(" -> ");
        }
        current = current->next;
    }
    printf(" -> NULL\n");
}

void free_singly_linked_list(SinglyLinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    free(list);
}

// Circular Linked List Implementation
CircularLinkedList* create_circular_linked_list() {
    CircularLinkedList *list = (CircularLinkedList*)malloc(sizeof(CircularLinkedList));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void insert_at_beginning_circular(CircularLinkedList *list, int data) {
    Node *new_node = create_node(data);
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
        new_node->next = new_node;
    } else {
        new_node->next = list->head;
        list->tail->next = new_node;
        list->head = new_node;
    }
    list->size++;
}

void insert_at_end_circular(CircularLinkedList *list, int data) {
    Node *new_node = create_node(data);
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
        new_node->next = new_node;
    } else {
        new_node->next = list->head;
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}

void insert_at_position_circular(CircularLinkedList *list, int data, int position) {
    if (position < 0 || position > list->size) {
        printf("Error: Invalid position\n");
        return;
    }
    
    if (position == 0) {
        insert_at_beginning_circular(list, data);
    } else if (position == list->size) {
        insert_at_end_circular(list, data);
    } else {
        Node *new_node = create_node(data);
        Node *current = list->head;
        
        for (int i = 0; i < position - 1; i++) {
            current = current->next;
        }
        
        new_node->next = current->next;
        current->next = new_node;
        list->size++;
    }
}

int delete_from_beginning_circular(CircularLinkedList *list) {
    if (list->head == NULL) {
        printf("Error: List is empty\n");
        return -1;
    }
    
    Node *temp = list->head;
    int data = temp->data;
    
    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->head = list->head->next;
        list->tail->next = list->head;
    }
    
    free(temp);
    list->size--;
    return data;
}

int delete_from_end_circular(CircularLinkedList *list) {
    if (list->head == NULL) {
        printf("Error: List is empty\n");
        return -1;
    }
    
    Node *temp = list->tail;
    int data = temp->data;
    
    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        Node *current = list->head;
        while (current->next != list->tail) {
            current = current->next;
        }
        current->next = list->head;
        list->tail = current;
    }
    
    free(temp);
    list->size--;
    return data;
}

int delete_at_position_circular(CircularLinkedList *list, int position) {
    if (position < 0 || position >= list->size) {
        printf("Error: Invalid position\n");
        return -1;
    }
    
    if (position == 0) {
        return delete_from_beginning_circular(list);
    } else if (position == list->size - 1) {
        return delete_from_end_circular(list);
    } else {
        Node *current = list->head;
        for (int i = 0; i < position - 1; i++) {
            current = current->next;
        }
        
        Node *temp = current->next;
        int data = temp->data;
        current->next = temp->next;
        free(temp);
        list->size--;
        return data;
    }
}

int search_circular(CircularLinkedList *list, int key) {
    if (list->head == NULL) {
        return -1;
    }
    
    Node *current = list->head;
    int position = 0;
    
    do {
        if (current->data == key) {
            return position;
        }
        current = current->next;
        position++;
    } while (current != list->head);
    
    return -1;
}

void print_circular(CircularLinkedList *list) {
    if (list->head == NULL) {
        printf("Circular Linked List [size=0]: Empty\n");
        return;
    }
    
    Node *current = list->head;
    printf("Circular Linked List [size=%d]: ", list->size);
    
    do {
        printf("%d", current->data);
        if (current->next != list->head) {
            printf(" -> ");
        }
        current = current->next;
    } while (current != list->head);
    
    printf(" -> %d (head)\n", list->head->data);
}

void free_circular_linked_list(CircularLinkedList *list) {
    if (list->head == NULL) {
        free(list);
        return;
    }
    
    Node *current = list->head;
    Node *temp;
    
    do {
        temp = current;
        current = current->next;
        free(temp);
    } while (current != list->head);
    
    free(list);
}

// Doubly Linked List Implementation
DoublyLinkedList* create_doubly_linked_list() {
    DoublyLinkedList *list = (DoublyLinkedList*)malloc(sizeof(DoublyLinkedList));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void insert_at_beginning_doubly(DoublyLinkedList *list, int data) {
    Node *new_node = create_node(data);
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        new_node->next = list->head;
        list->head->prev = new_node;
        list->head = new_node;
    }
    list->size++;
}

void insert_at_end_doubly(DoublyLinkedList *list, int data) {
    Node *new_node = create_node(data);
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        new_node->prev = list->tail;
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}

void insert_at_position_doubly(DoublyLinkedList *list, int data, int position) {
    if (position < 0 || position > list->size) {
        printf("Error: Invalid position\n");
        return;
    }
    
    if (position == 0) {
        insert_at_beginning_doubly(list, data);
    } else if (position == list->size) {
        insert_at_end_doubly(list, data);
    } else {
        Node *new_node = create_node(data);
        Node *current = list->head;
        
        for (int i = 0; i < position; i++) {
            current = current->next;
        }
        
        new_node->prev = current->prev;
        new_node->next = current;
        current->prev->next = new_node;
        current->prev = new_node;
        list->size++;
    }
}

int delete_from_beginning_doubly(DoublyLinkedList *list) {
    if (list->head == NULL) {
        printf("Error: List is empty\n");
        return -1;
    }
    
    Node *temp = list->head;
    int data = temp->data;
    
    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->head = list->head->next;
        list->head->prev = NULL;
    }
    
    free(temp);
    list->size--;
    return data;
}

int delete_from_end_doubly(DoublyLinkedList *list) {
    if (list->head == NULL) {
        printf("Error: List is empty\n");
        return -1;
    }
    
    Node *temp = list->tail;
    int data = temp->data;
    
    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->tail = list->tail->prev;
        list->tail->next = NULL;
    }
    
    free(temp);
    list->size--;
    return data;
}

int delete_at_position_doubly(DoublyLinkedList *list, int position) {
    if (position < 0 || position >= list->size) {
        printf("Error: Invalid position\n");
        return -1;
    }
    
    if (position == 0) {
        return delete_from_beginning_doubly(list);
    } else if (position == list->size - 1) {
        return delete_from_end_doubly(list);
    } else {
        Node *current = list->head;
        
        for (int i = 0; i < position; i++) {
            current = current->next;
        }
        
        current->prev->next = current->next;
        current->next->prev = current->prev;
        int data = current->data;
        free(current);
        list->size--;
        return data;
    }
}

int search_doubly(DoublyLinkedList *list, int key) {
    Node *current = list->head;
    int position = 0;
    
    while (current != NULL) {
        if (current->data == key) {
            return position;
        }
        current = current->next;
        position++;
    }
    
    return -1;
}

void print_doubly(DoublyLinkedList *list) {
    Node *current = list->head;
    printf("Doubly Linked List [size=%d]: ", list->size);
    
    while (current != NULL) {
        printf("%d", current->data);
        if (current->next != NULL) {
            printf(" <-> ");
        }
        current = current->next;
    }
    printf(" -> NULL\n");
}

void free_doubly_linked_list(DoublyLinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    free(list);
}

// Cycle Detection Functions
int has_cycle_singly(SinglyLinkedList *list) {
    if (list->head == NULL || list->head->next == NULL) {
        return 0;
    }
    
    Node *slow = list->head;
    Node *fast = list->head->next;
    
    while (fast != NULL && fast->next != NULL) {
        if (slow == fast) {
            return 1; // Cycle detected
        }
        slow = slow->next;
        fast = fast->next->next;
    }
    
    return 0; // No cycle
}

Node* find_cycle_start_singly(SinglyLinkedList *list) {
    if (list->head == NULL || list->head->next == NULL) {
        return NULL;
    }
    
    Node *slow = list->head;
    Node *fast = list->head->next;
    
    while (fast != NULL && fast->next != NULL) {
        if (slow == fast) {
            // Cycle detected, find the start
            slow = list->head;
            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
        slow = slow->next;
        fast = fast->next->next;
    }
    
    return NULL; // No cycle
}

void remove_cycle_singly(SinglyLinkedList *list) {
    Node *cycle_start = find_cycle_start_singly(list);
    if (cycle_start == NULL) {
        return; // No cycle
    }
    
    Node *current = cycle_start;
    while (current->next != cycle_start) {
        current = current->next;
    }
    current->next = NULL; // Break the cycle
    
    // Update tail if necessary
    if (list->tail == current) {
        list->tail = current;
    }
}