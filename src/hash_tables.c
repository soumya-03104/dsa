#include "../include/hash_tables.h"

// Hash function implementations
int hash_mod(int key, int capacity) {
    return abs(key) % capacity;
}

int hash_mod_prime(int key, int capacity) {
    // Using a prime number for better distribution
    const int prime = 7;
    return abs(key) % prime % capacity;
}

int hash_midsquare(int key, int capacity) {
    // Square the key and take middle digits
    long square = (long)key * key;
    int digits = 0;
    long temp = square;
    
    // Count digits
    while (temp != 0) {
        temp /= 10;
        digits++;
    }
    
    // Get middle digits
    int start = (digits - 2) / 2;
    int result = 0;
    temp = square;
    
    for (int i = 0; i <= start; i++) {
        if (i == start) {
            result = temp % 10;
        }
        temp /= 10;
    }
    
    return result % capacity;
}

int hash_folding(int key, int capacity) {
    // Split key into parts and sum them
    int sum = 0;
    int part = 100; // Split into parts of 3 digits
    
    while (key != 0) {
        sum += key % part;
        key /= part;
    }
    
    return abs(sum) % capacity;
}

// Hash table statistics functions
HashStats* create_hash_stats() {
    HashStats *stats = (HashStats*)malloc(sizeof(HashStats));
    stats->total_insertions = 0;
    stats->total_searches = 0;
    stats->total_deletions = 0;
    stats->collisions = 0;
    stats->max_chain_length = 0;
    return stats;
}

void update_hash_stats(HashStats *stats, int operation, int collision) {
    switch (operation) {
        case 1: // Insert
            stats->total_insertions++;
            break;
        case 2: // Search
            stats->total_searches++;
            break;
        case 3: // Delete
            stats->total_deletions++;
            break;
    }
    
    if (collision) {
        stats->collisions++;
    }
}

void print_hash_stats(HashStats *stats) {
    printf("Hash Table Statistics:\n");
    printf("  Total Insertions: %d\n", stats->total_insertions);
    printf("  Total Searches: %d\n", stats->total_searches);
    printf("  Total Deletions: %d\n", stats->total_deletions);
    printf("  Collisions: %d\n", stats->collisions);
    printf("  Max Chain Length: %d\n", stats->max_chain_length);
}

void free_hash_stats(HashStats *stats) {
    free(stats);
}

// Hash table functions with chaining
HashTable* create_hash_table(int capacity, int (*hash_function)(int, int)) {
    HashTable *table = (HashTable*)malloc(sizeof(HashTable));
    table->buckets = (HashEntry**)malloc(capacity * sizeof(HashEntry*));
    table->size = 0;
    table->capacity = capacity;
    table->hash_function = hash_function;
    
    for (int i = 0; i < capacity; i++) {
        table->buckets[i] = NULL;
    }
    
    return table;
}

void free_hash_table(HashTable *table) {
    for (int i = 0; i < table->capacity; i++) {
        HashEntry *current = table->buckets[i];
        while (current != NULL) {
            HashEntry *temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(table->buckets);
    free(table);
}

void insert_hash_table(HashTable *table, int key, int value) {
    int index = table->hash_function(key, table->capacity);
    HashEntry *current = table->buckets[index];
    HashEntry *prev = NULL;
    int collision = 0;
    
    // Check if key already exists
    while (current != NULL) {
        if (current->key == key) {
            // Update value if key exists
            current->value = value;
            return;
        }
        prev = current;
        current = current->next;
        collision = 1;
    }
    
    // Create new entry
    HashEntry *new_entry = (HashEntry*)malloc(sizeof(HashEntry));
    new_entry->key = key;
    new_entry->value = value;
    new_entry->next = NULL;
    
    if (prev == NULL) {
        table->buckets[index] = new_entry;
    } else {
        prev->next = new_entry;
        // Update max chain length
        int chain_length = 0;
        HashEntry *temp = table->buckets[index];
        while (temp != NULL) {
            chain_length++;
            temp = temp->next;
        }
        if (chain_length > table->size) {
            table->size = chain_length;
        }
    }
    
    table->size++;
    if (collision) {
        // Update statistics if needed
    }
}

int search_hash_table(HashTable *table, int key) {
    int index = table->hash_function(key, table->capacity);
    HashEntry *current = table->buckets[index];
    
    while (current != NULL) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    
    return -1; // Key not found
}

void delete_hash_table(HashTable *table, int key) {
    int index = table->hash_function(key, table->capacity);
    HashEntry *current = table->buckets[index];
    HashEntry *prev = NULL;
    
    while (current != NULL) {
        if (current->key == key) {
            if (prev == NULL) {
                table->buckets[index] = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            table->size--;
            return;
        }
        prev = current;
        current = current->next;
    }
}

void print_hash_table(HashTable *table) {
    printf("Hash Table [size=%d, capacity=%d]:\n", table->size, table->capacity);
    for (int i = 0; i < table->capacity; i++) {
        printf("  Bucket %d: ", i);
        HashEntry *current = table->buckets[i];
        while (current != NULL) {
            printf("(%d:%d)", current->key, current->value);
            if (current->next != NULL) {
                printf(" -> ");
            }
            current = current->next;
        }
        printf("\n");
    }
}

double load_factor(HashTable *table) {
    return (double)table->size / table->capacity;
}

// Open addressing functions
int linear_probe(int hash, int i, int capacity) {
    return (hash + i) % capacity;
}

int quadratic_probe(int hash, int i, int capacity) {
    return (hash + i * i) % capacity;
}

int double_hash_probe(int hash1, int hash2, int i, int capacity) {
    return (hash1 + i * hash2) % capacity;
}

OpenHashTable* create_open_hash_table(int capacity, int (*hash_function)(int, int)) {
    OpenHashTable *table = (OpenHashTable*)malloc(sizeof(OpenHashTable));
    table->entries = (OpenHashEntry*)malloc(capacity * sizeof(OpenHashEntry));
    table->size = 0;
    table->capacity = capacity;
    table->hash_function = hash_function;
    
    for (int i = 0; i < capacity; i++) {
        table->entries[i].status = EMPTY;
    }
    
    return table;
}

void free_open_hash_table(OpenHashTable *table) {
    free(table->entries);
    free(table);
}

void insert_open_hash_table(OpenHashTable *table, int key, int value) {
    if (table->size >= table->capacity) {
        printf("Error: Hash table is full\n");
        return;
    }
    
    int hash = table->hash_function(key, table->capacity);
    int index = hash;
    int i = 0;
    int collision = 0;
    
    // Linear probing for open addressing
    while (table->entries[index].status == OCCUPIED && table->entries[index].key != key) {
        i++;
        index = linear_probe(hash, i, table->capacity);
        collision = 1;
    }
    
    // Insert the entry
    table->entries[index].key = key;
    table->entries[index].value = value;
    table->entries[index].status = OCCUPIED;
    table->size++;
    
    if (collision) {
        // Handle collision if needed
    }
}

int search_open_hash_table(OpenHashTable *table, int key) {
    int hash = table->hash_function(key, table->capacity);
    int index = hash;
    int i = 0;
    
    while (table->entries[index].status != EMPTY) {
        if (table->entries[index].status == OCCUPIED && table->entries[index].key == key) {
            return table->entries[index].value;
        }
        i++;
        index = linear_probe(hash, i, table->capacity);
        
        // Prevent infinite loop
        if (i >= table->capacity) {
            break;
        }
    }
    
    return -1; // Key not found
}

void delete_open_hash_table(OpenHashTable *table, int key) {
    int hash = table->hash_function(key, table->capacity);
    int index = hash;
    int i = 0;
    
    while (table->entries[index].status != EMPTY) {
        if (table->entries[index].status == OCCUPIED && table->entries[index].key == key) {
            table->entries[index].status = DELETED;
            table->size--;
            return;
        }
        i++;
        index = linear_probe(hash, i, table->capacity);
        
        // Prevent infinite loop
        if (i >= table->capacity) {
            break;
        }
    }
}

void print_open_hash_table(OpenHashTable *table) {
    printf("Open Addressing Hash Table [size=%d, capacity=%d]:\n", table->size, table->capacity);
    for (int i = 0; i < table->capacity; i++) {
        printf("  Index %d: ", i);
        switch (table->entries[i].status) {
            case EMPTY:
                printf("EMPTY");
                break;
            case DELETED:
                printf("DELETED");
                break;
            case OCCUPIED:
                printf("OCCUPIED (%d:%d)", table->entries[i].key, table->entries[i].value);
                break;
        }
        printf("\n");
    }
}