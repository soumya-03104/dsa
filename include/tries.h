#ifndef TRIES_H
#define TRIES_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Trie node structure
typedef struct TrieNode {
    struct TrieNode *children[26]; // Assuming only lowercase English letters
    bool is_end_of_word;
    int frequency; // Optional: frequency of the word
} TrieNode;

// Trie structure
typedef struct {
    TrieNode *root;
    int word_count;
} Trie;

// Suffix tree node structure (simplified)
typedef struct SuffixNode {
    int start;
    int end;
    struct SuffixNode *children[256]; // For all possible characters
    struct SuffixNode *suffix_link;
    struct SuffixNode *output_link;
} SuffixNode;

// Suffix tree structure (simplified)
typedef struct {
    SuffixNode *root;
    char *text;
    int length;
} SuffixTree;

// Huffman tree node structure
typedef struct HuffmanNode {
    char data;
    unsigned freq;
    struct HuffmanNode *left, *right;
} HuffmanNode;

// Huffman tree structure
typedef struct {
    HuffmanNode *root;
    int size;
} HuffmanTree;

// Function prototypes for trie creation and manipulation
Trie* create_trie();
void free_trie(Trie *trie);
void insert_trie(Trie *trie, const char *word);
bool search_trie(Trie *trie, const char *word);
bool delete_trie(Trie *trie, const char *word);
bool starts_with_trie(Trie *trie, const char *prefix);
void print_all_words_trie(Trie *trie);
void print_words_with_prefix_trie(Trie *trie, const char *prefix);
int count_words_trie(Trie *trie);
int count_prefixes_trie(Trie *trie);

// Trie helper functions
TrieNode* create_trie_node();
void free_trie_nodes(TrieNode *node);
void print_trie_words(TrieNode *node, char *buffer, int depth);
void print_trie_words_with_prefix(TrieNode *node, char *buffer, int depth, const char *prefix);
bool delete_trie_helper(TrieNode *node, const char *word, int depth);
bool starts_with_trie_helper(TrieNode *node, const char *prefix);

// Function prototypes for suffix tree creation and manipulation
SuffixTree* create_suffix_tree(const char *text);
void free_suffix_tree(SuffixTree *st);
void build_suffix_tree(SuffixTree *st);
void print_suffix_tree(SuffixTree *st);
int count_substrings_suffix_tree(SuffixTree *st);
int count_distinct_substrings_suffix_tree(SuffixTree *st);
bool search_substring_suffix_tree(SuffixTree *st, const char *substring);

// Suffix tree helper functions
SuffixNode* create_suffix_node();
void free_suffix_nodes(SuffixNode *node);
void build_suffix_tree_naive(SuffixTree *st);
void print_suffix_nodes(SuffixTree *st, SuffixNode *node, int level);

// Function prototypes for Huffman encoding
HuffmanTree* create_huffman_tree();
void free_huffman_tree(HuffmanTree *ht);
HuffmanNode* build_huffman_tree(const char *text);
void encode_huffman(HuffmanNode *root, char *code, int index, char codes[256][256]);
void decode_huffman(HuffmanNode *root, const char *encoded, char *decoded);
void print_huffman_codes(HuffmanNode *root, char *code, int index);

// Huffman tree helper functions
HuffmanNode* create_huffman_node(char data, unsigned freq);
void free_huffman_nodes(HuffmanNode *node);
void min_heapify(HuffmanNode **array, int n, int i);
HuffmanNode* extract_min(HuffmanNode **array, int *size);
void insert_min_heap(HuffmanNode **array, int *size, HuffmanNode *node);
void build_min_heap(HuffmanNode **array, int n);

// Function prototypes for trie applications
void compute_spans(int arr[], int n, int spans[]);
void huffman_encode_file(const char *input_file, const char *output_file);
void huffman_decode_file(const char *input_file, const char *output_file);

#endif // TRIES_H