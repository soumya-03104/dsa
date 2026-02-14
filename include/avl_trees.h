#ifndef AVL_TREES_H
#define AVL_TREES_H

#include <stdio.h>
#include <stdlib.h>

// AVL tree node structure
typedef struct AVLNode {
    int data;
    struct AVLNode *left;
    struct AVLNode *right;
    int height;
} AVLNode;

// AVL tree structure
typedef struct {
    AVLNode *root;
    int size;
} AVLTree;

// Function prototypes for AVL tree creation and manipulation
AVLNode* create_avl_node(int data);
AVLTree* create_avl_tree();
void free_avl_tree(AVLTree *tree);
void insert_avl_tree(AVLTree *tree, int data);
AVLNode* delete_avl_tree(AVLTree *tree, int data);
AVLNode* search_avl_tree(AVLTree *tree, int data);
int height_avl_tree(AVLTree *tree);
int size_avl_tree(AVLTree *tree);
void print_avl_tree(AVLTree *tree);

// AVL tree traversal functions
void inorder_avl_traversal(AVLNode *root);
void preorder_avl_traversal(AVLNode *root);
void postorder_avl_traversal(AVLNode *root);
void levelorder_avl_traversal(AVLNode *root);

// AVL tree rotation functions
AVLNode* right_rotate(AVLNode *y);
AVLNode* left_rotate(AVLNode *x);
int get_balance_factor(AVLNode *node);
int get_node_height(AVLNode *node);

// AVL tree helper functions
AVLNode* insert_avl_node(AVLNode *node, int data);
AVLNode* delete_avl_node(AVLNode *node, int data);
AVLNode* find_min_avl_node(AVLNode *node);
AVLNode* find_max_avl_node(AVLNode *node);
AVLNode* find_successor_avl_node(AVLNode *root, AVLNode *node);
AVLNode* find_predecessor_avl_node(AVLNode *root, AVLNode *node);

// AVL tree utility functions
int is_avl_tree(AVLNode *root);
int get_tree_leaves_avl(AVLNode *root);
int get_tree_internal_nodes_avl(AVLNode *root);
void avl_sort(AVLTree *tree);

// AVL tree visualization functions
void print_avl_tree_levels(AVLNode *root);
void print_avl_tree_structure(AVLNode *root, int space);

#endif // AVL_TREES_H