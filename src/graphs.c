#include "../include/graphs.h"
#include "../include/queues.h"
#include "../include/stacks.h"
#include <limits.h>

// Graph creation and manipulation functions

// Create a new graph
Graph* create_graph(int num_vertices, bool is_directed) {
    Graph *graph = (Graph*)malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->is_directed = is_directed;
    
    // Allocate memory for adjacency list
    graph->adjacency_list = (GraphNode**)malloc(num_vertices * sizeof(GraphNode*));
    graph->in_degree = (int*)malloc(num_vertices * sizeof(int));
    graph->out_degree = (int*)malloc(num_vertices * sizeof(int));
    
    // Initialize adjacency list and degrees
    for (int i = 0; i < num_vertices; i++) {
        graph->adjacency_list[i] = NULL;
        graph->in_degree[i] = 0;
        graph->out_degree[i] = 0;
    }
    
    return graph;
}

// Free the memory used by a graph
void free_graph(Graph *graph) {
    if (graph == NULL) return;
    
    // Free all nodes in adjacency list
    for (int i = 0; i < graph->num_vertices; i++) {
        GraphNode *current = graph->adjacency_list[i];
        while (current != NULL) {
            GraphNode *temp = current;
            current = current->next;
            free(temp);
        }
    }
    
    // Free adjacency list and degree arrays
    free(graph->adjacency_list);
    free(graph->in_degree);
    free(graph->out_degree);
    
    // Free graph structure
    free(graph);
}

// Add an edge to the graph
void add_edge(Graph *graph, int src, int dest, int weight) {
    // Validate vertices
    if (src < 0 || src >= graph->num_vertices || dest < 0 || dest >= graph->num_vertices) {
        printf("Invalid vertex index\n");
        return;
    }
    
    // Create a new node for destination
    GraphNode *new_node = (GraphNode*)malloc(sizeof(GraphNode));
    new_node->vertex = dest;
    new_node->weight = weight;
    new_node->next = graph->adjacency_list[src];
    graph->adjacency_list[src] = new_node;
    
    // Update out degree of source
    graph->out_degree[src]++;
    
    // Update in degree of destination
    graph->in_degree[dest]++;
    
    // If graph is undirected, add reverse edge
    if (!graph->is_directed) {
        new_node = (GraphNode*)malloc(sizeof(GraphNode));
        new_node->vertex = src;
        new_node->weight = weight;
        new_node->next = graph->adjacency_list[dest];
        graph->adjacency_list[dest] = new_node;
        
        // Update degrees
        graph->out_degree[dest]++;
        graph->in_degree[src]++;
    }
}

// Remove an edge from the graph
void remove_edge(Graph *graph, int src, int dest) {
    // Validate vertices
    if (src < 0 || src >= graph->num_vertices || dest < 0 || dest >= graph->num_vertices) {
        printf("Invalid vertex index\n");
        return;
    }
    
    // Find and remove the edge from src to dest
    GraphNode *current = graph->adjacency_list[src];
    GraphNode *prev = NULL;
    
    while (current != NULL) {
        if (current->vertex == dest) {
            if (prev == NULL) {
                graph->adjacency_list[src] = current->next;
            } else {
                prev->next = current->next;
            }
            
            free(current);
            graph->out_degree[src]--;
            graph->in_degree[dest]--;
            
            // If graph is undirected, remove reverse edge
            if (!graph->is_directed) {
                current = graph->adjacency_list[dest];
                prev = NULL;
                
                while (current != NULL) {
                    if (current->vertex == src) {
                        if (prev == NULL) {
                            graph->adjacency_list[dest] = current->next;
                        } else {
                            prev->next = current->next;
                        }
                        
                        free(current);
                        graph->out_degree[dest]--;
                        graph->in_degree[src]--;
                        break;
                    }
                    
                    prev = current;
                    current = current->next;
                }
            }
            
            return;
        }
        
        prev = current;
        current = current->next;
    }
}

// Check if an edge exists in the graph
bool has_edge(Graph *graph, int src, int dest) {
    // Validate vertices
    if (src < 0 || src >= graph->num_vertices || dest < 0 || dest >= graph->num_vertices) {
        printf("Invalid vertex index\n");
        return false;
    }
    
    // Check if edge exists
    GraphNode *current = graph->adjacency_list[src];
    while (current != NULL) {
        if (current->vertex == dest) {
            return true;
        }
        current = current->next;
    }
    
    return false;
}

// Get the degree of a vertex
int get_degree(Graph *graph, int vertex) {
    // Validate vertex
    if (vertex < 0 || vertex >= graph->num_vertices) {
        printf("Invalid vertex index\n");
        return -1;
    }
    
    if (graph->is_directed) {
        return graph->in_degree[vertex] + graph->out_degree[vertex];
    } else {
        return graph->out_degree[vertex]; // In undirected graph, in_degree equals out_degree
    }
}

// Print the graph
void print_graph(Graph *graph) {
    printf("Graph with %d vertices (%s):\n", graph->num_vertices, 
           graph->is_directed ? "directed" : "undirected");
    
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("Vertex %d:", i);
        
        GraphNode *current = graph->adjacency_list[i];
        while (current != NULL) {
            printf(" -> %d (w=%d)", current->vertex, current->weight);
            current = current->next;
        }
        
        printf("\n");
    }
}

// Graph traversal algorithms

// Breadth-First Search
void bfs(Graph *graph, int start_vertex) {
    // Validate start vertex
    if (start_vertex < 0 || start_vertex >= graph->num_vertices) {
        printf("Invalid start vertex\n");
        return;
    }
    
    // Create a queue for BFS
    ArrayQueue *queue = create_array_queue(graph->num_vertices);
    bool *visited = (bool*)malloc(graph->num_vertices * sizeof(bool));
    
    // Mark all vertices as not visited
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = false;
    }
    
    // Mark the start vertex as visited and enqueue it
    visited[start_vertex] = true;
    enqueue_array_queue(queue, start_vertex);
    
    printf("BFS traversal starting from vertex %d:\n", start_vertex);
    
    while (!is_empty_array_queue(queue)) {
        // Dequeue a vertex and print it
        int current_vertex = dequeue_array_queue(queue);
        printf("%d ", current_vertex);
        
        // Get all adjacent vertices
        GraphNode *temp = graph->adjacency_list[current_vertex];
        while (temp != NULL) {
            // If adjacent vertex has not been visited, mark it visited and enqueue it
            if (!visited[temp->vertex]) {
                visited[temp->vertex] = true;
                enqueue_array_queue(queue, temp->vertex);
            }
            temp = temp->next;
        }
    }
    
    printf("\n");
    
    // Free memory
    free_array_queue(queue);
    free(visited);
}

// Depth-First Search (recursive)
void dfs(Graph *graph, int start_vertex) {
    // Validate start vertex
    if (start_vertex < 0 || start_vertex >= graph->num_vertices) {
        printf("Invalid start vertex\n");
        return;
    }
    
    bool *visited = (bool*)malloc(graph->num_vertices * sizeof(bool));
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = false;
    }
    
    printf("DFS traversal (recursive) starting from vertex %d:\n", start_vertex);
    dfs_recursive(graph, start_vertex, visited);
    printf("\n");
    
    free(visited);
}

// Helper function for recursive DFS
void dfs_recursive(Graph *graph, int vertex, bool *visited) {
    // Mark the current node as visited and print it
    visited[vertex] = true;
    printf("%d ", vertex);
    
    // Recur for all adjacent vertices
    GraphNode *temp = graph->adjacency_list[vertex];
    while (temp != NULL) {
        if (!visited[temp->vertex]) {
            dfs_recursive(graph, temp->vertex, visited);
        }
        temp = temp->next;
    }
}

// Depth-First Search (iterative)
void dfs_iterative(Graph *graph, int start_vertex) {
    // Validate start vertex
    if (start_vertex < 0 || start_vertex >= graph->num_vertices) {
        printf("Invalid start vertex\n");
        return;
    }
    
    // Create a stack for DFS
    ArrayStack *stack = create_array_stack(graph->num_vertices);
    bool *visited = (bool*)malloc(graph->num_vertices * sizeof(bool));
    
    // Mark all vertices as not visited
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = false;
    }
    
    // Push the start vertex
    push_array_stack(stack, start_vertex);
    
    printf("DFS traversal (iterative) starting from vertex %d:\n", start_vertex);
    
    while (!is_empty_array_stack(stack)) {
        // Pop a vertex from stack
        int current_vertex = pop_array_stack(stack);
        
        // If vertex has not been visited, mark it visited and print it
        if (!visited[current_vertex]) {
            visited[current_vertex] = true;
            printf("%d ", current_vertex);
        }
        
        // Get all adjacent vertices
        GraphNode *temp = graph->adjacency_list[current_vertex];
        while (temp != NULL) {
            // If adjacent vertex has not been visited, push it to stack
            if (!visited[temp->vertex]) {
                push_array_stack(stack, temp->vertex);
            }
            temp = temp->next;
        }
    }
    
    printf("\n");
    
    // Free memory
    free_array_stack(stack);
    free(visited);
}

// Union-Find (Disjoint Set Union) implementation

// Create a new Union-Find structure
UnionFind* create_union_find(int size) {
    UnionFind *uf = (UnionFind*)malloc(sizeof(UnionFind));
    uf->parent = (int*)malloc(size * sizeof(int));
    uf->rank = (int*)malloc(size * sizeof(int));
    uf->size = size;
    
    // Initialize each element as its own parent and rank 0
    for (int i = 0; i < size; i++) {
        uf->parent[i] = i;
        uf->rank[i] = 0;
    }
    
    return uf;
}

// Free the memory used by Union-Find
void free_union_find(UnionFind *uf) {
    if (uf == NULL) return;
    free(uf->parent);
    free(uf->rank);
    free(uf);
}

// Find with path compression
int find(UnionFind *uf, int x) {
    if (uf->parent[x] != x) {
        uf->parent[x] = find(uf, uf->parent[x]); // Path compression
    }
    return uf->parent[x];
}

// Union by rank
void union_sets(UnionFind *uf, int x, int y) {
    int x_root = find(uf, x);
    int y_root = find(uf, y);
    
    if (x_root == y_root) return; // Already in the same set
    
    // Union by rank
    if (uf->rank[x_root] < uf->rank[y_root]) {
        uf->parent[x_root] = y_root;
    } else if (uf->rank[x_root] > uf->rank[y_root]) {
        uf->parent[y_root] = x_root;
    } else {
        uf->parent[y_root] = x_root;
        uf->rank[x_root]++;
    }
}

// Check if two elements are connected
bool connected(UnionFind *uf, int x, int y) {
    return find(uf, x) == find(uf, y);
}

// Priority Queue implementation for graphs

// Create a new priority queue
PriorityQueue* create_priority_queue() {
    PriorityQueue *pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->head = NULL;
    return pq;
}

// Free the memory used by priority queue
void free_priority_queue(PriorityQueue *pq) {
    if (pq == NULL) return;
    
    PQNode *current = pq->head;
    while (current != NULL) {
        PQNode *temp = current;
        current = current->next;
        free(temp);
    }
    
    free(pq);
}

// Enqueue a vertex with priority
void enqueue_priority_queue(PriorityQueue *pq, int vertex, int priority) {
    PQNode *new_node = (PQNode*)malloc(sizeof(PQNode));
    new_node->vertex = vertex;
    new_node->priority = priority;
    new_node->next = NULL;
    
    // If queue is empty or new node has higher priority than head
    if (pq->head == NULL || priority < pq->head->priority) {
        new_node->next = pq->head;
        pq->head = new_node;
    } else {
        // Find the appropriate position to insert
        PQNode *current = pq->head;
        while (current->next != NULL && current->next->priority <= priority) {
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
}

// Dequeue vertex with highest priority (smallest priority value)
int dequeue_priority_queue(PriorityQueue *pq) {
    if (pq->head == NULL) {
        printf("Priority queue is empty\n");
        return -1;
    }
    
    PQNode *temp = pq->head;
    int vertex = temp->vertex;
    pq->head = pq->head->next;
    free(temp);
    
    return vertex;
}

// Check if priority queue is empty
bool is_empty_priority_queue(PriorityQueue *pq) {
    return pq->head == NULL;
}

// Decrease priority of a vertex (simplified implementation)
void decrease_priority(PriorityQueue *pq, int vertex, int new_priority) {
    // This is a simplified implementation that removes and reinserts
    // In a more efficient implementation, we would use a heap structure
    
    PQNode *prev = NULL;
    PQNode *current = pq->head;
    
    // Find the vertex
    while (current != NULL && current->vertex != vertex) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        printf("Vertex not found in priority queue\n");
        return;
    }
    
    // Remove the node
    if (prev == NULL) {
        pq->head = current->next;
    } else {
        prev->next = current->next;
    }
    
    // Reinsert with new priority
    enqueue_priority_queue(pq, vertex, new_priority);
}

// Helper functions for graph algorithms

// Print path from parent array
void print_path(int parent[], int j) {
    // Base case: source vertex
    if (parent[j] == -1) {
        printf("%d ", j);
        return;
    }
    
    print_path(parent, parent[j]);
    printf("%d ", j);
}

// Print shortest paths from distances and parent arrays
void print_shortest_paths(int distances[], int parent[], int num_vertices) {
    printf("Vertex\tDistance\tPath\n");
    for (int i = 0; i < num_vertices; i++) {
        printf("%d\t%d\t\t", i, distances[i]);
        print_path(parent, i);
        printf("\n");
    }
}

// Check if directed graph has a cycle
bool has_cycle_directed(Graph *graph) {
    bool *visited = (bool*)malloc(graph->num_vertices * sizeof(bool));
    bool *rec_stack = (bool*)malloc(graph->num_vertices * sizeof(bool));
    
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = false;
        rec_stack[i] = false;
    }
    
    for (int i = 0; i < graph->num_vertices; i++) {
        if (!visited[i] && has_cycle_directed_util(graph, i, visited, rec_stack)) {
            free(visited);
            free(rec_stack);
            return true;
        }
    }
    
    free(visited);
    free(rec_stack);
    return false;
}

// Helper function for cycle detection in directed graph
bool has_cycle_directed_util(Graph *graph, int vertex, bool *visited, bool *rec_stack) {
    if (!visited[vertex]) {
        visited[vertex] = true;
        rec_stack[vertex] = true;
        
        GraphNode *temp = graph->adjacency_list[vertex];
        while (temp != NULL) {
            if (!visited[temp->vertex] && has_cycle_directed_util(graph, temp->vertex, visited, rec_stack)) {
                return true;
            } else if (rec_stack[temp->vertex]) {
                return true;
            }
            temp = temp->next;
        }
    }
    
    rec_stack[vertex] = false;
    return false;
}

// Check if undirected graph has a cycle
bool has_cycle_undirected(Graph *graph) {
    bool *visited = (bool*)malloc(graph->num_vertices * sizeof(bool));
    
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = false;
    }
    
    for (int i = 0; i < graph->num_vertices; i++) {
        if (!visited[i]) {
            if (has_cycle_undirected_util(graph, i, -1, visited)) {
                free(visited);
                return true;
            }
        }
    }
    
    free(visited);
    return false;
}

// Helper function for cycle detection in undirected graph
bool has_cycle_undirected_util(Graph *graph, int vertex, int parent, bool *visited) {
    visited[vertex] = true;
    
    GraphNode *temp = graph->adjacency_list[vertex];
    while (temp != NULL) {
        if (!visited[temp->vertex]) {
            if (has_cycle_undirected_util(graph, temp->vertex, vertex, visited)) {
                return true;
            }
        } else if (temp->vertex != parent) {
            return true;
        }
        temp = temp->next;
    }
    
    return false;
}

// Check if graph is bipartite
bool is_bipartite(Graph *graph, int start_vertex) {
    // Validate start vertex
    if (start_vertex < 0 || start_vertex >= graph->num_vertices) {
        printf("Invalid start vertex\n");
        return false;
    }
    
    int *color = (int*)malloc(graph->num_vertices * sizeof(int));
    for (int i = 0; i < graph->num_vertices; i++) {
        color[i] = -1; // -1: uncolored, 0: color 0, 1: color 1
    }
    
    color[start_vertex] = 0;
    
    ArrayQueue *queue = create_array_queue(graph->num_vertices);
    enqueue_array_queue(queue, start_vertex);
    
    while (!is_empty_array_queue(queue)) {
        int current_vertex = dequeue_array_queue(queue);
        
        GraphNode *temp = graph->adjacency_list[current_vertex];
        while (temp != NULL) {
            if (color[temp->vertex] == -1) {
                color[temp->vertex] = 1 - color[current_vertex];
                enqueue_array_queue(queue, temp->vertex);
            } else if (color[temp->vertex] == color[current_vertex]) {
                free_array_queue(queue);
                free(color);
                return false;
            }
            temp = temp->next;
        }
    }
    
    free_array_queue(queue);
    free(color);
    return true;
}

// Topological sort
void topological_sort(Graph *graph, int *order, int *order_size) {
    if (graph->is_directed) {
        // Calculate in-degrees
        int *in_degree = (int*)malloc(graph->num_vertices * sizeof(int));
        for (int i = 0; i < graph->num_vertices; i++) {
            in_degree[i] = 0;
        }
        
        // Calculate in-degrees
        for (int i = 0; i < graph->num_vertices; i++) {
            GraphNode *temp = graph->adjacency_list[i];
            while (temp != NULL) {
                in_degree[temp->vertex]++;
                temp = temp->next;
            }
        }
        
        // Create a queue for vertices with in-degree 0
        ArrayQueue *queue = create_array_queue(graph->num_vertices);
        for (int i = 0; i < graph->num_vertices; i++) {
            if (in_degree[i] == 0) {
                enqueue_array_queue(queue, i);
            }
        }
        
        int count = 0;
        
        while (!is_empty_array_queue(queue)) {
            int u = dequeue_array_queue(queue);
            order[count++] = u;
            
            GraphNode *temp = graph->adjacency_list[u];
            while (temp != NULL) {
                if (--in_degree[temp->vertex] == 0) {
                    enqueue_array_queue(queue, temp->vertex);
                }
                temp = temp->next;
            }
        }
        
        *order_size = count;
        
        if (count != graph->num_vertices) {
            printf("Graph has a cycle, topological sort not possible\n");
        }
        
        free_array_queue(queue);
        free(in_degree);
    } else {
        printf("Topological sort is only defined for directed acyclic graphs\n");
        *order_size = 0;
    }
}

// Strongly connected components (Kosaraju's algorithm)
void strongly_connected_components(Graph *graph) {
    // This is a placeholder implementation
    printf("Strongly connected components detection (placeholder)\n");
}

// Minimum Spanning Tree algorithms

// Kruskal's MST algorithm
Edge* kruskal_mst(Graph *graph, int *mst_size) {
    // Create array of all edges
    Edge *edges = (Edge*)malloc(graph->num_vertices * graph->num_vertices * sizeof(Edge));
    int edge_count = 0;
    
    // Collect all edges
    for (int i = 0; i < graph->num_vertices; i++) {
        GraphNode *temp = graph->adjacency_list[i];
        while (temp != NULL) {
            if (graph->is_directed || i < temp->vertex) { // Avoid duplicate edges in undirected graph
                edges[edge_count].src = i;
                edges[edge_count].dest = temp->vertex;
                edges[edge_count].weight = temp->weight;
                edge_count++;
            }
            temp = temp->next;
        }
    }
    
    // Sort edges by weight (using bubble sort for simplicity)
    for (int i = 0; i < edge_count - 1; i++) {
        for (int j = 0; j < edge_count - i - 1; j++) {
            if (edges[j].weight > edges[j + 1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }
    
    // Create Union-Find structure
    UnionFind *uf = create_union_find(graph->num_vertices);
    
    // Create MST array
    Edge *mst = (Edge*)malloc((graph->num_vertices - 1) * sizeof(Edge));
    *mst_size = 0;
    
    // Process edges in sorted order
    for (int i = 0; i < edge_count && *mst_size < graph->num_vertices - 1; i++) {
        int src = edges[i].src;
        int dest = edges[i].dest;
        
        if (!connected(uf, src, dest)) {
            mst[*mst_size] = edges[i];
            (*mst_size)++;
            union_sets(uf, src, dest);
        }
    }
    
    // Free memory
    free(edges);
    free_union_find(uf);
    
    return mst;
}

// Prim's MST algorithm
Edge* prim_mst(Graph *graph, int *mst_size) {
    Edge *mst = (Edge*)malloc((graph->num_vertices - 1) * sizeof(Edge));
    *mst_size = 0;
    
    // Priority queue to store vertices with their key values
    PriorityQueue *pq = create_priority_queue();
    
    // Array to store key values and parent pointers
    int *key = (int*)malloc(graph->num_vertices * sizeof(int));
    int *parent = (int*)malloc(graph->num_vertices * sizeof(int));
    bool *in_mst = (bool*)malloc(graph->num_vertices * sizeof(bool));
    
    // Initialize all keys as infinite and parent as -1
    for (int i = 0; i < graph->num_vertices; i++) {
        key[i] = INT_MAX;
        parent[i] = -1;
        in_mst[i] = false;
    }
    
    // Start with vertex 0
    key[0] = 0;
    enqueue_priority_queue(pq, 0, key[0]);
    
    while (!is_empty_priority_queue(pq)) {
        // Extract vertex with minimum key
        int u = dequeue_priority_queue(pq);
        in_mst[u] = true;
        
        // Add edge to MST if parent is not -1
        if (parent[u] != -1) {
            mst[*mst_size].src = parent[u];
            mst[*mst_size].dest = u;
            mst[*mst_size].weight = key[u];
            (*mst_size)++;
        }
        
        // Update key values for adjacent vertices
        GraphNode *temp = graph->adjacency_list[u];
        while (temp != NULL) {
            int v = temp->vertex;
            
            if (!in_mst[v] && temp->weight < key[v]) {
                parent[v] = u;
                key[v] = temp->weight;
                decrease_priority(pq, v, key[v]);
            }
            temp = temp->next;
        }
    }
    
    // Free memory
    free_priority_queue(pq);
    free(key);
    free(parent);
    free(in_mst);
    
    return mst;
}

// Shortest Path algorithms

// Dijkstra's algorithm
int* dijkstra(Graph *graph, int start_vertex, int *distances) {
    // Validate start vertex
    if (start_vertex < 0 || start_vertex >= graph->num_vertices) {
        printf("Invalid start vertex\n");
        return NULL;
    }
    
    // Allocate memory for distances and parent arrays
    distances = (int*)malloc(graph->num_vertices * sizeof(int));
    int *parent = (int*)malloc(graph->num_vertices * sizeof(int));
    
    // Priority queue for vertices
    PriorityQueue *pq = create_priority_queue();
    
    // Initialize distances and parent
    for (int i = 0; i < graph->num_vertices; i++) {
        distances[i] = INT_MAX;
        parent[i] = -1;
    }
    
    // Set distance of start vertex to 0
    distances[start_vertex] = 0;
    enqueue_priority_queue(pq, start_vertex, distances[start_vertex]);
    
    while (!is_empty_priority_queue(pq)) {
        // Extract vertex with minimum distance
        int u = dequeue_priority_queue(pq);
        
        // If we found a shorter path to this vertex already, skip it
        if (distances[u] < pq->head->priority) {
            continue;
        }
        
        // Update distances for adjacent vertices
        GraphNode *temp = graph->adjacency_list[u];
        while (temp != NULL) {
            int v = temp->vertex;
            int weight = temp->weight;
            
            if (distances[u] != INT_MAX && distances[v] > distances[u] + weight) {
                distances[v] = distances[u] + weight;
                parent[v] = u;
                decrease_priority(pq, v, distances[v]);
            }
            temp = temp->next;
        }
    }
    
    // Free priority queue
    free_priority_queue(pq);
    
    // Print shortest paths
    print_shortest_paths(distances, parent, graph->num_vertices);
    
    // Free parent array
    free(parent);
    
    return distances;
}

// Bellman-Ford algorithm
int* bellman_ford(Graph *graph, int start_vertex, int *distances, bool *has_negative_cycle) {
    // Validate start vertex
    if (start_vertex < 0 || start_vertex >= graph->num_vertices) {
        printf("Invalid start vertex\n");
        return NULL;
    }
    
    // Allocate memory for distances
    distances = (int*)malloc(graph->num_vertices * sizeof(int));
    
    // Initialize distances
    for (int i = 0; i < graph->num_vertices; i++) {
        distances[i] = INT_MAX;
    }
    distances[start_vertex] = 0;
    
    // Relax all edges |V| - 1 times
    for (int i = 0; i < graph->num_vertices - 1; i++) {
        for (int u = 0; u < graph->num_vertices; u++) {
            GraphNode *temp = graph->adjacency_list[u];
            while (temp != NULL) {
                int v = temp->vertex;
                int weight = temp->weight;
                
                if (distances[u] != INT_MAX && distances[v] > distances[u] + weight) {
                    distances[v] = distances[u] + weight;
                }
                temp = temp->next;
            }
        }
    }
    
    // Check for negative weight cycles
    *has_negative_cycle = false;
    for (int u = 0; u < graph->num_vertices; u++) {
        GraphNode *temp = graph->adjacency_list[u];
        while (temp != NULL) {
            int v = temp->vertex;
            int weight = temp->weight;
            
            if (distances[u] != INT_MAX && distances[v] > distances[u] + weight) {
                *has_negative_cycle = true;
                printf("Graph contains negative weight cycle\n");
                free(distances);
                return NULL;
            }
            temp = temp->next;
        }
    }
    
    return distances;
}

// BFS shortest path for unweighted graphs
int* bfs_shortest_path(Graph *graph, int start_vertex, int *distances) {
    // Validate start vertex
    if (start_vertex < 0 || start_vertex >= graph->num_vertices) {
        printf("Invalid start vertex\n");
        return NULL;
    }
    
    // Allocate memory for distances and parent
    distances = (int*)malloc(graph->num_vertices * sizeof(int));
    int *parent = (int*)malloc(graph->num_vertices * sizeof(int));
    
    // Initialize distances and parent
    for (int i = 0; i < graph->num_vertices; i++) {
        distances[i] = INT_MAX;
        parent[i] = -1;
    }
    
    // Create a queue for BFS
    ArrayQueue *queue = create_array_queue(graph->num_vertices);
    
    // Mark the start vertex as visited and enqueue it
    distances[start_vertex] = 0;
    enqueue_array_queue(queue, start_vertex);
    
    while (!is_empty_array_queue(queue)) {
        // Dequeue a vertex
        int current_vertex = dequeue_array_queue(queue);
        
        // Get all adjacent vertices
        GraphNode *temp = graph->adjacency_list[current_vertex];
        while (temp != NULL) {
            int adjacent_vertex = temp->vertex;
            
            // If adjacent vertex has not been visited
            if (distances[adjacent_vertex] == INT_MAX) {
                distances[adjacent_vertex] = distances[current_vertex] + 1;
                parent[adjacent_vertex] = current_vertex;
                enqueue_array_queue(queue, adjacent_vertex);
            }
            temp = temp->next;
        }
    }
    
    // Print shortest paths
    print_shortest_paths(distances, parent, graph->num_vertices);
    
    // Free memory
    free_array_queue(queue);
    free(parent);
    
    return distances;
}