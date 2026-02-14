#ifndef GRAPHS_H
#define GRAPHS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

// Graph node structure for adjacency list
typedef struct GraphNode {
    int vertex;
    int weight; // For weighted graphs
    struct GraphNode *next;
} GraphNode;

// Graph structure
typedef struct {
    int num_vertices;
    bool is_directed;
    GraphNode **adjacency_list;
    int *in_degree; // For directed graphs
    int *out_degree; // For directed graphs
} Graph;

// Structure for Union-Find (Disjoint Set Union)
typedef struct {
    int *parent;
    int *rank;
    int size;
} UnionFind;

// Structure for edges
typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

// Structure for priority queue nodes (used in Prim's and Dijkstra's)
typedef struct PQNode {
    int vertex;
    int priority;
    struct PQNode *next;
} PQNode;

// Priority Queue structure
typedef struct {
    PQNode *head;
} PriorityQueue;

// Function prototypes for graph creation and manipulation
Graph* create_graph(int num_vertices, bool is_directed);
void free_graph(Graph *graph);
void add_edge(Graph *graph, int src, int dest, int weight);
void remove_edge(Graph *graph, int src, int dest);
bool has_edge(Graph *graph, int src, int dest);
int get_degree(Graph *graph, int vertex);
void print_graph(Graph *graph);

// Graph traversal algorithms
void bfs(Graph *graph, int start_vertex);
void dfs(Graph *graph, int start_vertex);
void dfs_recursive(Graph *graph, int vertex, bool *visited);
void dfs_iterative(Graph *graph, int start_vertex);

// Function prototypes for Union-Find (Disjoint Set Union)
UnionFind* create_union_find(int size);
void free_union_find(UnionFind *uf);
int find(UnionFind *uf, int x);
void union_sets(UnionFind *uf, int x, int y);
bool connected(UnionFind *uf, int x, int y);

// Function prototypes for Minimum Spanning Tree algorithms
Edge* kruskal_mst(Graph *graph, int *mst_size);
Edge* prim_mst(Graph *graph, int *mst_size);

// Function prototypes for Shortest Path algorithms
int* dijkstra(Graph *graph, int start_vertex, int *distances);
int* bellman_ford(Graph *graph, int start_vertex, int *distances, bool *has_negative_cycle);
int* bfs_shortest_path(Graph *graph, int start_vertex, int *distances);

// Priority Queue helper functions
PriorityQueue* create_priority_queue();
void free_priority_queue(PriorityQueue *pq);
void enqueue_priority_queue(PriorityQueue *pq, int vertex, int priority);
int dequeue_priority_queue(PriorityQueue *pq);
bool is_empty_priority_queue(PriorityQueue *pq);
void decrease_priority(PriorityQueue *pq, int vertex, int new_priority);

// Helper functions for graph algorithms
void print_path(int parent[], int j);
void print_shortest_paths(int distances[], int parent[], int num_vertices);
bool has_cycle_directed(Graph *graph);
bool has_cycle_undirected(Graph *graph);
bool is_bipartite(Graph *graph, int start_vertex);
void topological_sort(Graph *graph, int *order, int *order_size);
void strongly_connected_components(Graph *graph);

#endif // GRAPHS_H