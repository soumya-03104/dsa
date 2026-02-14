#ifndef BINARY_TREES_H
#define BINARY_TREES_H

#include <stdio.h>
#include <stdlib.h>

// Binary tree node structure
typedef struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

// Binary tree structure
typedef struct {
    TreeNode *root;
    int size;
} BinaryTree;

// Binary Search Tree (BST) structure
typedef struct {
    TreeNode *root;
    int size;
} BST;

// Function prototypes for binary tree creation and manipulation
TreeNode* create_node(int data);
BinaryTree* create_binary_tree();
void free_binary_tree(BinaryTree *tree);
void insert_binary_tree(BinaryTree *tree, int data);
void delete_binary_tree(BinaryTree *tree, int data);
TreeNode* search_binary_tree(BinaryTree *tree, int data);
int height_binary_tree(BinaryTree *tree);
int size_binary_tree(BinaryTree *tree);
void print_binary_tree(BinaryTree *tree);

// Tree traversal functions
void inorder_traversal(TreeNode *root);
void preorder_traversal(TreeNode *root);
void postorder_traversal(TreeNode *root);
void levelorder_traversal(TreeNode *root);

// Function prototypes for BST operations
BST* create_bst();
void free_bst(BST *bst);
void insert_bst(BST *bst, int data);
TreeNode* search_bst(BST *bst, int data);
TreeNode* delete_bst(BST *bst, int data);
TreeNode* find_min_bst(BST *bst);
TreeNode* find_max_bst(BST *bst);
TreeNode* find_successor_bst(BST *bst, int data);
TreeNode* find_predecessor_bst(BST *bst, int data);
void bst_sort(BST *bst);

// Helper functions for BST operations
TreeNode* insert_bst_node(TreeNode *root, int data);
TreeNode* delete_bst_node(TreeNode *root, int data);
TreeNode* find_min_node(TreeNode *root);
TreeNode* find_max_node(TreeNode *root);
TreeNode* find_successor_node(TreeNode *root, TreeNode *node);
TreeNode* find_predecessor_node(TreeNode *root, TreeNode *node);

// Tree utility functions
int is_full_binary_tree(TreeNode *root);
int is_complete_binary_tree(TreeNode *root);
int is_perfect_binary_tree(TreeNode *root);
int is_balanced_binary_tree(TreeNode *root);
int get_tree_height(TreeNode *root);
int get_tree_size(TreeNode *root);
int get_tree_leaves(TreeNode *root);
int get_tree_internal_nodes(TreeNode *root);

// Tree visualization functions
void print_tree(TreeNode *root, int space);
void print_tree_levels(TreeNode *root);

#endif // BINARY_TREES_H