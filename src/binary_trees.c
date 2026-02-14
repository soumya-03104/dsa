#include "../include/binary_trees.h"
#include "../include/queues.h"

// Helper function to create a new node
TreeNode* create_node(int data) {
    TreeNode *new_node = (TreeNode*)malloc(sizeof(TreeNode));
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Helper function to free nodes recursively
void free_nodes(TreeNode *node) {
    if (node == NULL) return;
    free_nodes(node->left);
    free_nodes(node->right);
    free(node);
}

// Create a new binary tree
BinaryTree* create_binary_tree() {
    BinaryTree *tree = (BinaryTree*)malloc(sizeof(BinaryTree));
    tree->root = NULL;
    tree->size = 0;
    return tree;
}

// Free the memory used by a binary tree
void free_binary_tree(BinaryTree *tree) {
    if (tree == NULL) return;
    
    free_nodes(tree->root);
    free(tree);
}

// Insert a node into a binary tree (level order)
void insert_binary_tree(BinaryTree *tree, int data) {
    if (tree == NULL) return;
    
    TreeNode *new_node = create_node(data);
    
    if (tree->root == NULL) {
        tree->root = new_node;
        tree->size++;
        return;
    }
    
    // Use a queue to find the appropriate position
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)tree->root);
    
    while (!is_empty_linked_list_queue(queue)) {
        TreeNode *current = (TreeNode*)dequeue_linked_list_queue(queue);
        
        if (current->left == NULL) {
            current->left = new_node;
            tree->size++;
            free_linked_list_queue(queue);
            return;
        } else {
            enqueue_linked_list_queue(queue, (int)current->left);
        }
        
        if (current->right == NULL) {
            current->right = new_node;
            tree->size++;
            free_linked_list_queue(queue);
            return;
        } else {
            enqueue_linked_list_queue(queue, (int)current->right);
        }
    }
    
    free_linked_list_queue(queue);
}

// Delete a node from a binary tree
void delete_binary_tree(BinaryTree *tree, int data) {
    if (tree == NULL || tree->root == NULL) return;
    
    TreeNode *node_to_delete = NULL;
    TreeNode *parent = NULL;
    TreeNode *current = tree->root;
    
    // Find the node to delete and its parent
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)tree->root);
    
    while (!is_empty_linked_list_queue(queue)) {
        current = (TreeNode*)dequeue_linked_list_queue(queue);
        
        if (current->data == data) {
            node_to_delete = current;
            break;
        }
        
        if (current->left != NULL) {
            enqueue_linked_list_queue(queue, (int)current->left);
        }
        if (current->right != NULL) {
            enqueue_linked_list_queue(queue, (int)current->right);
        }
    }
    
    free_linked_list_queue(queue);
    
    if (node_to_delete == NULL) return;
    
    // Find the deepest node and its parent
    TreeNode *deepest_node = current;
    TreeNode *deepest_parent = NULL;
    LinkedListQueue *queue2 = create_linked_list_queue();
    enqueue_linked_list_queue(queue2, (int)tree->root);
    
    while (!is_empty_linked_list_queue(queue2)) {
        TreeNode *temp = (TreeNode*)dequeue_linked_list_queue(queue2);
        
        if (temp->left != NULL) {
            enqueue_linked_list_queue(queue2, (int)temp->left);
            if (temp->left == current) {
                deepest_parent = temp;
            }
        }
        if (temp->right != NULL) {
            enqueue_linked_list_queue(queue2, (int)temp->right);
            if (temp->right == current) {
                deepest_parent = temp;
            }
        }
    }
    
    free_linked_list_queue(queue2);
    
    // If the node to delete is not the deepest node
    if (current != deepest_node) {
        current->data = deepest_node->data;
        
        // Remove the deepest node
        if (deepest_parent->left == deepest_node) {
            deepest_parent->left = NULL;
        } else {
            deepest_parent->right = NULL;
        }
        
        free(deepest_node);
    } else {
        // If the node to delete is the root and has no children
        if (current == tree->root && current->left == NULL && current->right == NULL) {
            tree->root = NULL;
        }
        // If the node to delete is a leaf node
        else if (current->left == NULL && current->right == NULL) {
            if (parent->left == current) {
                parent->left = NULL;
            } else {
                parent->right = NULL;
            }
        }
        free(current);
    }
    
    tree->size--;
}

// Search for a node in a binary tree
TreeNode* search_binary_tree(BinaryTree *tree, int data) {
    if (tree == NULL || tree->root == NULL) return NULL;
    
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)tree->root);
    
    while (!is_empty_linked_list_queue(queue)) {
        TreeNode *current = (TreeNode*)dequeue_linked_list_queue(queue);
        
        if (current->data == data) {
            free_linked_list_queue(queue);
            return current;
        }
        
        if (current->left != NULL) {
            enqueue_linked_list_queue(queue, (int)current->left);
        }
        if (current->right != NULL) {
            enqueue_linked_list_queue(queue, (int)current->right);
        }
    }
    
    free_linked_list_queue(queue);
    return NULL;
}

// Get the height of a binary tree
int height_binary_tree(BinaryTree *tree) {
    if (tree == NULL || tree->root == NULL) return 0;
    
    int height = 0;
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)tree->root);
    
    while (!is_empty_linked_list_queue(queue)) {
        int level_size = size_linked_list_queue(queue);
        height++;
        
        for (int i = 0; i < level_size; i++) {
            TreeNode *current = (TreeNode*)dequeue_linked_list_queue(queue);
            
            if (current->left != NULL) {
                enqueue_linked_list_queue(queue, (int)current->left);
            }
            if (current->right != NULL) {
                enqueue_linked_list_queue(queue, (int)current->right);
            }
        }
    }
    
    free_linked_list_queue(queue);
    return height;
}

// Get the size of a binary tree
int size_binary_tree(BinaryTree *tree) {
    return tree->size;
}

// Print a binary tree (level order)
void print_binary_tree(BinaryTree *tree) {
    if (tree == NULL || tree->root == NULL) {
        printf("Binary Tree: Empty\n");
        return;
    }
    
    printf("Binary Tree [size=%d]:\n", tree->size);
    print_tree_levels(tree->root);
}

// Tree traversal functions
void inorder_traversal(TreeNode *root) {
    if (root == NULL) return;
    
    inorder_traversal(root->left);
    printf("%d ", root->data);
    inorder_traversal(root->right);
}

void preorder_traversal(TreeNode *root) {
    if (root == NULL) return;
    
    printf("%d ", root->data);
    preorder_traversal(root->left);
    preorder_traversal(root->right);
}

void postorder_traversal(TreeNode *root) {
    if (root == NULL) return;
    
    postorder_traversal(root->left);
    postorder_traversal(root->right);
    printf("%d ", root->data);
}

void levelorder_traversal(TreeNode *root) {
    if (root == NULL) return;
    
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)root);
    
    while (!is_empty_linked_list_queue(queue)) {
        TreeNode *current = (TreeNode*)dequeue_linked_list_queue(queue);
        printf("%d ", current->data);
        
        if (current->left != NULL) {
            enqueue_linked_list_queue(queue, (int)current->left);
        }
        if (current->right != NULL) {
            enqueue_linked_list_queue(queue, (int)current->right);
        }
    }
    
    free_linked_list_queue(queue);
}

// BST functions
BST* create_bst() {
    BST *bst = (BST*)malloc(sizeof(BST));
    bst->root = NULL;
    bst->size = 0;
    return bst;
}

void free_bst(BST *bst) {
    if (bst == NULL) return;
    free_binary_tree((BinaryTree*)bst);
}

void insert_bst(BST *bst, int data) {
    bst->root = insert_bst_node(bst->root, data);
    bst->size++;
}

TreeNode* insert_bst_node(TreeNode *root, int data) {
    if (root == NULL) {
        return create_node(data);
    }
    
    if (data < root->data) {
        root->left = insert_bst_node(root->left, data);
    } else if (data > root->data) {
        root->right = insert_bst_node(root->right, data);
    }
    
    return root;
}

TreeNode* search_bst(BST *bst, int data) {
    TreeNode *current = bst->root;
    
    while (current != NULL) {
        if (data == current->data) {
            return current;
        } else if (data < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    return NULL;
}

TreeNode* delete_bst(BST *bst, int data) {
    TreeNode *node_to_delete = search_bst(bst, data);
    if (node_to_delete == NULL) return NULL;
    
    bst->root = delete_bst_node(bst->root, data);
    bst->size--;
    return node_to_delete;
}

TreeNode* delete_bst_node(TreeNode *root, int data) {
    if (root == NULL) return NULL;
    
    if (data < root->data) {
        root->left = delete_bst_node(root->left, data);
    } else if (data > root->data) {
        root->right = delete_bst_node(root->right, data);
    } else {
        // Node with only one child or no child
        if (root->left == NULL) {
            TreeNode *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            TreeNode *temp = root->left;
            free(root);
            return temp;
        }
        
        // Node with two children: get inorder successor (smallest in right subtree)
        TreeNode *temp = find_min_node(root->right);
        root->data = temp->data;
        root->right = delete_bst_node(root->right, temp->data);
    }
    
    return root;
}

TreeNode* find_min_bst(BST *bst) {
    return find_min_node(bst->root);
}

TreeNode* find_min_node(TreeNode *root) {
    TreeNode *current = root;
    while (current != NULL && current->left != NULL) {
        current = current->left;
    }
    return current;
}

TreeNode* find_max_bst(BST *bst) {
    return find_max_node(bst->root);
}

TreeNode* find_max_node(TreeNode *root) {
    TreeNode *current = root;
    while (current != NULL && current->right != NULL) {
        current = current->right;
    }
    return current;
}

TreeNode* find_successor_bst(BST *bst, int data) {
    TreeNode *node = search_bst(bst, data);
    if (node == NULL) return NULL;
    return find_successor_node(bst->root, node);
}

TreeNode* find_successor_node(TreeNode *root, TreeNode *node) {
    if (node->right != NULL) {
        return find_min_node(node->right);
    }
    
    TreeNode *successor = NULL;
    TreeNode *current = root;
    
    while (current != NULL) {
        if (node->data < current->data) {
            successor = current;
            current = current->left;
        } else if (node->data > current->data) {
            current = current->right;
        } else {
            break;
        }
    }
    
    return successor;
}

TreeNode* find_predecessor_bst(BST *bst, int data) {
    TreeNode *node = search_bst(bst, data);
    if (node == NULL) return NULL;
    return find_predecessor_node(bst->root, node);
}

TreeNode* find_predecessor_node(TreeNode *root, TreeNode *node) {
    if (node->left != NULL) {
        return find_max_node(node->left);
    }
    
    TreeNode *predecessor = NULL;
    TreeNode *current = root;
    
    while (current != NULL) {
        if (node->data > current->data) {
            predecessor = current;
            current = current->right;
        } else if (node->data < current->data) {
            current = current->left;
        } else {
            break;
        }
    }
    
    return predecessor;
}

void bst_sort(BST *bst) {
    printf("BST Sort: ");
    inorder_traversal(bst->root);
    printf("\n");
}

// Tree utility functions
int is_full_binary_tree(TreeNode *root) {
    if (root == NULL) return 1;
    
    if (root->left == NULL && root->right == NULL) return 1;
    
    if (root->left != NULL && root->right != NULL) {
        return is_full_binary_tree(root->left) && is_full_binary_tree(root->right);
    }
    
    return 0;
}

int is_complete_binary_tree(TreeNode *root) {
    if (root == NULL) return 1;
    
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)root);
    int flag = 0;
    
    while (!is_empty_linked_list_queue(queue)) {
        TreeNode *current = (TreeNode*)dequeue_linked_list_queue(queue);
        
        if (current->left != NULL) {
            if (flag) return 0;
            enqueue_linked_list_queue(queue, (int)current->left);
        } else {
            flag = 1;
        }
        
        if (current->right != NULL) {
            if (flag) return 0;
            enqueue_linked_list_queue(queue, (int)current->right);
        } else {
            flag = 1;
        }
    }
    
    free_linked_list_queue(queue);
    return 1;
}

int is_perfect_binary_tree(TreeNode *root) {
    if (root == NULL) return 1;
    
    int height = get_tree_height(root);
    int size = get_tree_size(root);
    
    // A perfect binary tree of height h has 2^(h+1) - 1 nodes
    return size == (1 << (height + 1)) - 1;
}

int is_balanced_binary_tree(TreeNode *root) {
    if (root == NULL) return 1;
    
    int left_height = get_tree_height(root->left);
    int right_height = get_tree_height(root->right);
    
    if (abs(left_height - right_height) <= 1) {
        return is_balanced_binary_tree(root->left) && is_balanced_binary_tree(root->right);
    }
    
    return 0;
}

int get_tree_height(TreeNode *root) {
    if (root == NULL) return 0;
    
    int left_height = get_tree_height(root->left);
    int right_height = get_tree_height(root->right);
    
    return 1 + (left_height > right_height ? left_height : right_height);
}

int get_tree_size(TreeNode *root) {
    if (root == NULL) return 0;
    
    return 1 + get_tree_size(root->left) + get_tree_size(root->right);
}

int get_tree_leaves(TreeNode *root) {
    if (root == NULL) return 0;
    
    if (root->left == NULL && root->right == NULL) return 1;
    
    return get_tree_leaves(root->left) + get_tree_leaves(root->right);
}

int get_tree_internal_nodes(TreeNode *root) {
    if (root == NULL) return 0;
    
    if (root->left == NULL && root->right == NULL) return 0;
    
    return 1 + get_tree_internal_nodes(root->left) + get_tree_internal_nodes(root->right);
}

// Tree visualization functions
void print_tree(TreeNode *root, int space) {
    if (root == NULL) return;
    
    space += 5;
    
    print_tree(root->right, space);
    
    printf("\n");
    for (int i = 5; i < space; i++) {
        printf(" ");
    }
    printf("%d\n", root->data);
    
    print_tree(root->left, space);
}

void print_tree_levels(TreeNode *root) {
    if (root == NULL) return;
    
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)root);
    
    while (!is_empty_linked_list_queue(queue)) {
        int level_size = size_linked_list_queue(queue);
        
        for (int i = 0; i < level_size; i++) {
            TreeNode *current = (TreeNode*)dequeue_linked_list_queue(queue);
            printf("%d ", current->data);
            
            if (current->left != NULL) {
                enqueue_linked_list_queue(queue, (int)current->left);
            }
            if (current->right != NULL) {
                enqueue_linked_list_queue(queue, (int)current->right);
            }
        }
        printf("\n");
    }
    
    free_linked_list_queue(queue);
}