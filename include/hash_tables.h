#ifndef HASH_TABLES_H
#define HASH_TABLES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Hash table entry structure
typedef struct HashEntry {
    int key;
    int value;
    struct HashEntry *next; // For chaining
} HashEntry;

// Hash table structure
typedef struct {
    HashEntry **buckets;
    int size;
    int capacity;
    int (*hash_function)(int, int);
} HashTable;

// Hash function prototypes
int hash_mod(int key, int capacity);
int hash_mod_prime(int key, int capacity);
int hash_midsquare(int key, int capacity);
int hash_folding(int key, int capacity);

// Hash table function prototypes
HashTable* create_hash_table(int capacity, int (*hash_function)(int, int));
void free_hash_table(HashTable *table);
void insert_hash_table(HashTable *table, int key, int value);
int search_hash_table(HashTable *table, int key);
void delete_hash_table(HashTable *table, int key);
void print_hash_table(HashTable *table);
double load_factor(HashTable *table);

// Hash table statistics
typedef struct {
    int total_insertions;
    int total_searches;
    int total_deletions;
    int collisions;
    int max_chain_length;
} HashStats;

// Function prototypes for hash table statistics
HashStats* create_hash_stats();
void update_hash_stats(HashStats *stats, int operation, int collision);
void print_hash_stats(HashStats *stats);
void free_hash_stats(HashStats *stats);

// Open addressing structures and functions
typedef enum { EMPTY, DELETED, OCCUPIED } HashStatus;

typedef struct OpenHashEntry {
    int key;
    int value;
    HashStatus status;
} OpenHashEntry;

typedef struct {
    OpenHashEntry *entries;
    int size;
    int capacity;
    int (*hash_function)(int, int);
} OpenHashTable;

// Open addressing function prototypes
OpenHashTable* create_open_hash_table(int capacity, int (*hash_function)(int, int));
void free_open_hash_table(OpenHashTable *table);
void insert_open_hash_table(OpenHashTable *table, int key, int value);
int search_open_hash_table(OpenHashTable *table, int key);
void delete_open_hash_table(OpenHashTable *table, int key);
void print_open_hash_table(OpenHashTable *table);

// Linear probing
int linear_probe(int hash, int i, int capacity);
// Quadratic probing
int quadratic_probe(int hash, int i, int capacity);
// Double hashing
int double_hash_probe(int hash1, int hash2, int i, int capacity);

#endif // HASH_TABLES_H