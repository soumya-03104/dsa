#include "../include/avl_trees.h"
#include "../include/queues.h"

// Helper function to create a new AVL node
AVLNode* create_avl_node(int data) {
    AVLNode *new_node = (AVLNode*)malloc(sizeof(AVLNode));
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->height = 1; // New node is initially added at leaf
    return new_node;
}

// Create a new AVL tree
AVLTree* create_avl_tree() {
    AVLTree *tree = (AVLTree*)malloc(sizeof(AVLTree));
    tree->root = NULL;
    tree->size = 0;
    return tree;
}

// Helper function to free AVL nodes recursively
void free_avl_nodes(AVLNode *node) {
    if (node == NULL) return;
    free_avl_nodes(node->left);
    free_avl_nodes(node->right);
    free(node);
}

// Free the memory used by an AVL tree
void free_avl_tree(AVLTree *tree) {
    if (tree == NULL) return;
    free_avl_nodes(tree->root);
    free(tree);
}

// Get the height of a node
int get_node_height(AVLNode *node) {
    if (node == NULL) return 0;
    return node->height;
}

// Get the balance factor of a node
int get_balance_factor(AVLNode *node) {
    if (node == NULL) return 0;
    return get_node_height(node->left) - get_node_height(node->right);
}

// Right rotation
AVLNode* right_rotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    y->height = 1 + (get_node_height(y->left) > get_node_height(y->right) ? 
                    get_node_height(y->left) : get_node_height(y->right));
    x->height = 1 + (get_node_height(x->left) > get_node_height(x->right) ? 
                    get_node_height(x->left) : get_node_height(x->right));

    // Return new root
    return x;
}

// Left rotation
AVLNode* left_rotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    x->height = 1 + (get_node_height(x->left) > get_node_height(x->right) ? 
                    get_node_height(x->left) : get_node_height(x->right));
    y->height = 1 + (get_node_height(y->left) > get_node_height(y->right) ? 
                    get_node_height(y->left) : get_node_height(y->right));

    // Return new root
    return y;
}

// Insert a node into an AVL tree
void insert_avl_tree(AVLTree *tree, int data) {
    tree->root = insert_avl_node(tree->root, data);
    tree->size++;
}

// Helper function to insert a node into an AVL tree
AVLNode* insert_avl_node(AVLNode *node, int data) {
    // Perform standard BST insertion
    if (node == NULL) {
        return create_avl_node(data);
    }

    if (data < node->data) {
        node->left = insert_avl_node(node->left, data);
    } else if (data > node->data) {
        node->right = insert_avl_node(node->right, data);
    } else {
        // Duplicate data not allowed
        return node;
    }

    // Update height of this ancestor node
    node->height = 1 + (get_node_height(node->left) > get_node_height(node->right) ? 
                    get_node_height(node->left) : get_node_height(node->right));

    // Get the balance factor to check if this node became unbalanced
    int balance = get_balance_factor(node);

    // If unbalanced, there are 4 cases

    // Left Left Case
    if (balance > 1 && data < node->left->data) {
        return right_rotate(node);
    }

    // Right Right Case
    if (balance < -1 && data > node->right->data) {
        return left_rotate(node);
    }

    // Left Right Case
    if (balance > 1 && data > node->left->data) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }

    // Right Left Case
    if (balance < -1 && data < node->right->data) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }

    // Return the unchanged node pointer
    return node;
}

// Delete a node from an AVL tree
AVLNode* delete_avl_tree(AVLTree *tree, int data) {
    AVLNode *node_to_delete = search_avl_tree(tree, data);
    if (node_to_delete == NULL) return NULL;
    
    tree->root = delete_avl_node(tree->root, data);
    tree->size--;
    return node_to_delete;
}

// Helper function to delete a node from an AVL tree
AVLNode* delete_avl_node(AVLNode *root, int data) {
    // Perform standard BST delete
    if (root == NULL) {
        return root;
    }

    if (data < root->data) {
        root->left = delete_avl_node(root->left, data);
    } else if (data > root->data) {
        root->right = delete_avl_node(root->right, data);
    } else {
        // Node with only one child or no child
        if ((root->left == NULL) || (root->right == NULL)) {
            AVLNode *temp = root->left ? root->left : root->right;

            // No child case
            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else { // One child case
                *root = *temp; // Copy the contents of the non-empty child
            }
            free(temp);
        } else {
            // Node with two children: Get the inorder successor (smallest in the right subtree)
            AVLNode *temp = find_min_avl_node(root->right);

            // Copy the inorder successor's data to this node
            root->data = temp->data;

            // Delete the inorder successor
            root->right = delete_avl_node(root->right, temp->data);
        }
    }

    // If the tree had only one node then return
    if (root == NULL) {
        return root;
    }

    // Update height of the current node
    root->height = 1 + (get_node_height(root->left) > get_node_height(root->right) ? 
                    get_node_height(root->left) : get_node_height(root->right));

    // Get the balance factor
    int balance = get_balance_factor(root);

    // If unbalanced, there are 4 cases

    // Left Left Case
    if (balance > 1 && get_balance_factor(root->left) >= 0) {
        return right_rotate(root);
    }

    // Left Right Case
    if (balance > 1 && get_balance_factor(root->left) < 0) {
        root->left = left_rotate(root->left);
        return right_rotate(root);
    }

    // Right Right Case
    if (balance < -1 && get_balance_factor(root->right) <= 0) {
        return left_rotate(root);
    }

    // Right Left Case
    if (balance < -1 && get_balance_factor(root->right) > 0) {
        root->right = right_rotate(root->right);
        return left_rotate(root);
    }

    return root;
}

// Search for a node in an AVL tree
AVLNode* search_avl_tree(AVLTree *tree, int data) {
    AVLNode *current = tree->root;
    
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

// Get the height of an AVL tree
int height_avl_tree(AVLTree *tree) {
    return get_node_height(tree->root);
}

// Get the size of an AVL tree
int size_avl_tree(AVLTree *tree) {
    return tree->size;
}

// Print an AVL tree (level order)
void print_avl_tree(AVLTree *tree) {
    if (tree == NULL || tree->root == NULL) {
        printf("AVL Tree: Empty\n");
        return;
    }
    
    printf("AVL Tree [size=%d, height=%d]:\n", tree->size, get_node_height(tree->root));
    print_avl_tree_levels(tree->root);
}

// AVL tree traversal functions
void inorder_avl_traversal(AVLNode *root) {
    if (root == NULL) return;
    
    inorder_avl_traversal(root->left);
    printf("%d ", root->data);
    inorder_avl_traversal(root->right);
}

void preorder_avl_traversal(AVLNode *root) {
    if (root == NULL) return;
    
    printf("%d ", root->data);
    preorder_avl_traversal(root->left);
    preorder_avl_traversal(root->right);
}

void postorder_avl_traversal(AVLNode *root) {
    if (root == NULL) return;
    
    postorder_avl_traversal(root->left);
    postorder_avl_traversal(root->right);
    printf("%d ", root->data);
}

void levelorder_avl_traversal(AVLNode *root) {
    if (root == NULL) return;
    
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)root);
    
    while (!is_empty_linked_list_queue(queue)) {
        AVLNode *current = (AVLNode*)dequeue_linked_list_queue(queue);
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

// AVL tree helper functions
AVLNode* find_min_avl_node(AVLNode *node) {
    AVLNode *current = node;
    while (current != NULL && current->left != NULL) {
        current = current->left;
    }
    return current;
}

AVLNode* find_max_avl_node(AVLNode *node) {
    AVLNode *current = node;
    while (current != NULL && current->right != NULL) {
        current = current->right;
    }
    return current;
}

AVLNode* find_successor_avl_node(AVLNode *root, AVLNode *node) {
    if (node->right != NULL) {
        return find_min_avl_node(node->right);
    }
    
    AVLNode *successor = NULL;
    AVLNode *current = root;
    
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

AVLNode* find_predecessor_avl_node(AVLNode *root, AVLNode *node) {
    if (node->left != NULL) {
        return find_max_avl_node(node->left);
    }
    
    AVLNode *predecessor = NULL;
    AVLNode *current = root;
    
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

// AVL tree utility functions
int is_avl_tree(AVLNode *root) {
    if (root == NULL) return 1;
    
    int balance = get_balance_factor(root);
    if (balance < -1 || balance > 1) return 0;
    
    return is_avl_tree(root->left) && is_avl_tree(root->right);
}

int get_tree_leaves_avl(AVLNode *root) {
    if (root == NULL) return 0;
    
    if (root->left == NULL && root->right == NULL) return 1;
    
    return get_tree_leaves_avl(root->left) + get_tree_leaves_avl(root->right);
}

int get_tree_internal_nodes_avl(AVLNode *root) {
    if (root == NULL) return 0;
    
    if (root->left == NULL && root->right == NULL) return 0;
    
    return 1 + get_tree_internal_nodes_avl(root->left) + get_tree_internal_nodes_avl(root->right);
}

void avl_sort(AVLTree *tree) {
    printf("AVL Sort: ");
    inorder_avl_traversal(tree->root);
    printf("\n");
}

// AVL tree visualization functions
void print_avl_tree_levels(AVLNode *root) {
    if (root == NULL) return;
    
    LinkedListQueue *queue = create_linked_list_queue();
    enqueue_linked_list_queue(queue, (int)root);
    
    while (!is_empty_linked_list_queue(queue)) {
        int level_size = size_linked_list_queue(queue);
        
        for (int i = 0; i < level_size; i++) {
            AVLNode *current = (AVLNode*)dequeue_linked_list_queue(queue);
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

void print_avl_tree_structure(AVLNode *root, int space) {
    if (root == NULL) return;
    
    space += 5;
    
    print_avl_tree_structure(root->right, space);
    
    printf("\n");
    for (int i = 5; i < space; i++) {
        printf(" ");
    }
    printf("%d (h=%d)\n", root->data, root->height);
    
    print_avl_tree_structure(root->left, space);
}