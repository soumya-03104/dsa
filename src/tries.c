#include "../include/tries.h"
#include "../include/queues.h"

// Trie implementation

// Helper function to create a trie node
TrieNode* create_trie_node() {
    TrieNode *node = (TrieNode*)malloc(sizeof(TrieNode));
    node->is_end_of_word = false;
    node->frequency = 0;
    
    for (int i = 0; i < 26; i++) {
        node->children[i] = NULL;
    }
    
    return node;
}

// Create a new trie
Trie* create_trie() {
    Trie *trie = (Trie*)malloc(sizeof(Trie));
    trie->root = create_trie_node();
    trie->word_count = 0;
    return trie;
}

// Helper function to free trie nodes recursively
void free_trie_nodes(TrieNode *node) {
    if (node == NULL) return;
    
    for (int i = 0; i < 26; i++) {
        free_trie_nodes(node->children[i]);
    }
    
    free(node);
}

// Free the memory used by a trie
void free_trie(Trie *trie) {
    if (trie == NULL) return;
    free_trie_nodes(trie->root);
    free(trie);
}

// Insert a word into the trie
void insert_trie(Trie *trie, const char *word) {
    TrieNode *current = trie->root;
    
    for (int i = 0; word[i] != '\0'; i++) {
        int index = word[i] - 'a';
        
        if (current->children[index] == NULL) {
            current->children[index] = create_trie_node();
        }
        
        current = current->children[index];
    }
    
    current->is_end_of_word = true;
    current->frequency++;
    trie->word_count++;
}

// Search for a word in the trie
bool search_trie(Trie *trie, const char *word) {
    TrieNode *current = trie->root;
    
    for (int i = 0; word[i] != '\0'; i++) {
        int index = word[i] - 'a';
        
        if (current->children[index] == NULL) {
            return false;
        }
        
        current = current->children[index];
    }
    
    return current != NULL && current->is_end_of_word;
}

// Delete a word from the trie
bool delete_trie(Trie *trie, const char *word) {
    return delete_trie_helper(trie->root, word, 0);
}

// Helper function to delete a word from the trie
bool delete_trie_helper(TrieNode *node, const char *word, int depth) {
    if (node == NULL) return false;
    
    // If we've reached the end of the word
    if (word[depth] == '\0') {
        if (node->is_end_of_word) {
            node->is_end_of_word = false;
            node->frequency = 0;
            
            // If node has no children, it can be deleted
            bool has_children = false;
            for (int i = 0; i < 26; i++) {
                if (node->children[i] != NULL) {
                    has_children = true;
                    break;
                }
            }
            
            return !has_children;
        }
        return false;
    }
    
    int index = word[depth] - 'a';
    bool should_delete_child = delete_trie_helper(node->children[index], word, depth + 1);
    
    if (should_delete_child) {
        free(node->children[index]);
        node->children[index] = NULL;
        
        // If current node is not end of word and has no other children, it can be deleted
        if (!node->is_end_of_word) {
            bool has_children = false;
            for (int i = 0; i < 26; i++) {
                if (node->children[i] != NULL) {
                    has_children = true;
                    break;
                }
            }
            
            return !has_children;
        }
    }
    
    return false;
}

// Check if any word in the trie starts with the given prefix
bool starts_with_trie(Trie *trie, const char *prefix) {
    return starts_with_trie_helper(trie->root, prefix);
}

// Helper function to check if any word starts with the prefix
bool starts_with_trie_helper(TrieNode *node, const char *prefix) {
    for (int i = 0; prefix[i] != '\0'; i++) {
        int index = prefix[i] - 'a';
        
        if (node->children[index] == NULL) {
            return false;
        }
        
        node = node->children[index];
    }
    
    return true;
}

// Print all words in the trie
void print_all_words_trie(Trie *trie) {
    char buffer[100];
    print_trie_words(trie->root, buffer, 0);
}

// Helper function to print words in the trie
void print_trie_words(TrieNode *node, char *buffer, int depth) {
    if (node == NULL) return;
    
    if (node->is_end_of_word) {
        buffer[depth] = '\0';
        printf("%s (freq=%d)\n", buffer, node->frequency);
    }
    
    for (int i = 0; i < 26; i++) {
        if (node->children[i] != NULL) {
            buffer[depth] = 'a' + i;
            print_trie_words(node->children[i], buffer, depth + 1);
        }
    }
}

// Print all words with a given prefix
void print_words_with_prefix_trie(Trie *trie, const char *prefix) {
    TrieNode *current = trie->root;
    
    // First, navigate to the node corresponding to the prefix
    for (int i = 0; prefix[i] != '\0'; i++) {
        int index = prefix[i] - 'a';
        
        if (current->children[index] == NULL) {
            printf("No words found with prefix: %s\n", prefix);
            return;
        }
        
        current = current->children[index];
    }
    
    // Now print all words from this node
    char buffer[100];
    int prefix_len = 0;
    while (prefix[prefix_len] != '\0') {
        buffer[prefix_len] = prefix[prefix_len];
        prefix_len++;
    }
    
    print_trie_words_with_prefix(current, buffer, prefix_len, prefix);
}

// Helper function to print words with a given prefix
void print_trie_words_with_prefix(TrieNode *node, char *buffer, int depth, const char *prefix) {
    if (node == NULL) return;
    
    if (node->is_end_of_word) {
        buffer[depth] = '\0';
        printf("%s\n", buffer);
    }
    
    for (int i = 0; i < 26; i++) {
        if (node->children[i] != NULL) {
            buffer[depth] = 'a' + i;
            print_trie_words_with_prefix(node->children[i], buffer, depth + 1, prefix);
        }
    }
}

// Count the number of words in the trie
int count_words_trie(Trie *trie) {
    return trie->word_count;
}

// Count the number of prefixes in the trie
int count_prefixes_trie(Trie *trie) {
    int count = 0;
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)trie->root);
    
    while (!is_empty_linked_list_queue(queue)) {
        TrieNode *current = (TrieNode*)dequeue_linked_list_queue(queue);
        
        for (int i = 0; i < 26; i++) {
            if (current->children[i] != NULL) {
                count++;
                enqueue_linked_list_queue(queue, (int)current->children[i]);
            }
        }
    }
    
    free_linked_list_queue(queue);
    return count;
}

// Suffix tree implementation (simplified)

// Helper function to create a suffix node
SuffixNode* create_suffix_node() {
    SuffixNode *node = (SuffixNode*)malloc(sizeof(SuffixNode));
    node->start = 0;
    node->end = 0;
    node->suffix_link = NULL;
    node->output_link = NULL;
    
    for (int i = 0; i < 256; i++) {
        node->children[i] = NULL;
    }
    
    return node;
}

// Create a new suffix tree
SuffixTree* create_suffix_tree(const char *text) {
    SuffixTree *st = (SuffixTree*)malloc(sizeof(SuffixTree));
    st->text = strdup(text);
    st->length = strlen(text);
    st->root = create_suffix_node();
    build_suffix_tree(st);
    return st;
}

// Free the memory used by a suffix tree
void free_suffix_tree(SuffixTree *st) {
    if (st == NULL) return;
    free_suffix_nodes(st->root);
    free(st->text);
    free(st);
}

// Helper function to free suffix nodes recursively
void free_suffix_nodes(SuffixNode *node) {
    if (node == NULL) return;
    
    for (int i = 0; i < 256; i++) {
        free_suffix_nodes(node->children[i]);
    }
    
    free(node);
}

// Build a suffix tree (naive implementation)
void build_suffix_tree(SuffixTree *st) {
    build_suffix_tree_naive(st);
}

// Helper function to build a suffix tree using naive approach
void build_suffix_tree_naive(SuffixTree *st) {
    for (int i = 0; i < st->length; i++) {
        SuffixNode *current = st->root;
        
        for (int j = i; j < st->length; j++) {
            char c = st->text[j];
            
            if (current->children[(unsigned char)c] == NULL) {
                SuffixNode *new_node = create_suffix_node();
                new_node->start = j;
                new_node->end = st->length - 1;
                current->children[(unsigned char)c] = new_node;
            }
            
            current = current->children[(unsigned char)c];
        }
    }
}

// Print the suffix tree
void print_suffix_tree(SuffixTree *st) {
    print_suffix_nodes(st, st->root, 0);
}

// Helper function to print suffix nodes
void print_suffix_nodes(SuffixTree *st, SuffixNode *node, int level) {
    if (node == NULL) return;
    
    printf("Level %d: ", level);
    if (node->start <= node->end) {
        printf("Substring: %.*s\n", node->end - node->start + 1, st->text + node->start);
    } else {
        printf("Root\n");
    }
    
    for (int i = 0; i < 256; i++) {
        if (node->children[i] != NULL) {
            print_suffix_nodes(st, node->children[i], level + 1);
        }
    }
}

// Count the number of substrings in the suffix tree
int count_substrings_suffix_tree(SuffixTree *st) {
    int count = 0;
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)st->root);
    
    while (!is_empty_linked_list_queue(queue)) {
        SuffixNode *current = (SuffixNode*)dequeue_linked_list_queue(queue);
        
        for (int i = 0; i < 256; i++) {
            if (current->children[i] != NULL) {
                count++;
                enqueue_linked_list_queue(queue, (int)current->children[i]);
            }
        }
    }
    
    free_linked_list_queue(queue);
    return count;
}

// Count the number of distinct substrings in the suffix tree
int count_distinct_substrings_suffix_tree(SuffixTree *st) {
    return count_substrings_suffix_tree(st);
}

// Search for a substring in the suffix tree
bool search_substring_suffix_tree(SuffixTree *st, const char *substring) {
    SuffixNode *current = st->root;
    
    for (int i = 0; substring[i] != '\0'; i++) {
        char c = substring[i];
        
        if (current->children[(unsigned char)c] == NULL) {
            return false;
        }
        
        current = current->children[(unsigned char)c];
    }
    
    return true;
}

// Huffman encoding implementation

// Helper function to create a Huffman node
HuffmanNode* create_huffman_node(char data, unsigned freq) {
    HuffmanNode *node = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    node->data = data;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Create a new Huffman tree
HuffmanTree* create_huffman_tree() {
    HuffmanTree *ht = (HuffmanTree*)malloc(sizeof(HuffmanTree));
    ht->root = NULL;
    ht->size = 0;
    return ht;
}

// Free the memory used by a Huffman tree
void free_huffman_tree(HuffmanTree *ht) {
    if (ht == NULL) return;
    free_huffman_nodes(ht->root);
    free(ht);
}

// Helper function to free Huffman nodes recursively
void free_huffman_nodes(HuffmanNode *node) {
    if (node == NULL) return;
    free_huffman_nodes(node->left);
    free_huffman_nodes(node->right);
    free(node);
}

// Build a Huffman tree from text
HuffmanNode* build_huffman_tree(const char *text) {
    // Count frequency of each character
    unsigned freq[256] = {0};
    for (int i = 0; text[i] != '\0'; i++) {
        freq[(unsigned char)text[i]]++;
    }
    
    // Create a min-heap of nodes
    HuffmanNode *nodes[256];
    int size = 0;
    
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            nodes[size] = create_huffman_node((char)i, freq[i]);
            size++;
        }
    }
    
    // Build min-heap
    build_min_heap(nodes, size);
    
    // Build Huffman tree
    while (size > 1) {
        HuffmanNode *left = extract_min(nodes, &size);
        HuffmanNode *right = extract_min(nodes, &size);
        
        HuffmanNode *parent = create_huffman_node('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        
        insert_min_heap(nodes, &size, parent);
    }
    
    return nodes[0];
}

// Min-heap helper functions
void min_heapify(HuffmanNode **array, int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < n && array[left]->freq < array[smallest]->freq) {
        smallest = left;
    }
    
    if (right < n && array[right]->freq < array[smallest]->freq) {
        smallest = right;
    }
    
    if (smallest != i) {
        HuffmanNode *temp = array[i];
        array[i] = array[smallest];
        array[smallest] = temp;
        min_heapify(array, n, smallest);
    }
}

HuffmanNode* extract_min(HuffmanNode **array, int *size) {
    if (*size == 0) return NULL;
    
    HuffmanNode *min = array[0];
    array[0] = array[*size - 1];
    (*size)--;
    
    min_heapify(array, *size, 0);
    return min;
}

void insert_min_heap(HuffmanNode **array, int *size, HuffmanNode *node) {
    (*size)++;
    int i = *size - 1;
    
    while (i > 0 && array[(i - 1) / 2]->freq > node->freq) {
        array[i] = array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    
    array[i] = node;
}

void build_min_heap(HuffmanNode **array, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        min_heapify(array, n, i);
    }
}

// Encode text using Huffman codes
void encode_huffman(HuffmanNode *root, char *code, int index, char codes[256][256]) {
    if (root->left) {
        code[index] = '0';
        encode_huffman(root->left, code, index + 1, codes);
    }
    
    if (root->right) {
        code[index] = '1';
        encode_huffman(root->right, code, index + 1, codes);
    }
    
    if (!root->left && !root->right) {
        code[index] = '\0';
        strcpy(codes[(unsigned char)root->data], code);
    }
}

// Decode text using Huffman tree
void decode_huffman(HuffmanNode *root, const char *encoded, char *decoded) {
    HuffmanNode *current = root;
    int i = 0;
    int j = 0;
    
    while (encoded[i] != '\0') {
        if (encoded[i] == '0') {
            current = current->left;
        } else {
            current = current->right;
        }
        
        if (current->left == NULL && current->right == NULL) {
            decoded[j++] = current->data;
            current = root;
        }
        
        i++;
    }
    
    decoded[j] = '\0';
}

// Print Huffman codes
void print_huffman_codes(HuffmanNode *root, char *code, int index) {
    if (root->left) {
        code[index] = '0';
        print_huffman_codes(root->left, code, index + 1);
    }
    
    if (root->right) {
        code[index] = '1';
        print_huffman_codes(root->right, code, index + 1);
    }
    
    if (!root->left && !root->right) {
        code[index] = '\0';
        printf("%c: %s\n", root->data, code);
    }
}

// Trie applications

// Compute spans for computing stock spans problem
void compute_spans(int arr[], int n, int spans[]) {
    // Create a stack to store indices
    int *stack = (int*)malloc(n * sizeof(int));
    int top = -1;
    
    // Span for first element is always 1
    stack[++top] = 0;
    spans[0] = 1;
    
    // Calculate span for remaining elements
    for (int i = 1; i < n; i++) {
        // Pop elements from stack while stack is not empty and top of stack is smaller than current element
        while (top >= 0 && arr[stack[top]] <= arr[i]) {
            top--;
        }
        
        // If stack becomes empty, then current element is greater than all elements before it
        if (top == -1) {
            spans[i] = i + 1;
        } else {
            // Current element is smaller than the element at top of stack
            spans[i] = i - stack[top];
        }
        
        // Push current element to stack
        stack[++top] = i;
    }
    
    free(stack);
}

// Huffman encode a file (placeholder implementation)
void huffman_encode_file(const char *input_file, const char *output_file) {
    printf("Huffman encoding file: %s to %s\n", input_file, output_file);
    // Implementation would involve reading the file, building Huffman tree,
    // and encoding the content
}

// Huffman decode a file (placeholder implementation)
void huffman_decode_file(const char *input_file, const char *output_file) {
    printf("Huffman decoding file: %s to %s\n", input_file, output_file);
    // Implementation would involve reading the encoded file and decoding it
    // using the Huffman tree
}