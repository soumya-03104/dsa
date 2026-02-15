# Graph Algorithms: Notes & Analysis

## Table of Contents
1. [Kruskal's Algorithm (MST)](#1-kruskals-algorithm-mst)
2. [Prim's Algorithm (MST)](#2-prims-algorithm-mst)
3. [Dijkstra's Algorithm (Shortest Path)](#3-dijkstras-algorithm-shortest-path)
4. [Bellman-Ford Algorithm (Shortest Path)](#4-bellman-ford-algorithm-shortest-path)
5. [Comparison Summary](#5-comparison-summary)

---

## 1. Kruskal's Algorithm (MST)

### Purpose
Find the **Minimum Spanning Tree (MST)** of a connected, undirected, weighted graph.

### Key Idea
Build MST by **adding edges in order of increasing weight**, skipping edges that would create a cycle.

### Algorithm Steps
1. Sort all edges by weight (ascending)
2. Initialize MST as empty
3. For each edge (smallest to largest):
   - If adding edge doesn't form a cycle, add to MST
   - Use Union-Find to detect cycles
4. Stop when MST has (V-1) edges

### Pseudocode
```
KRUSKAL(G):
    MST = {}
    Sort edges E by weight
    
    for each edge (u, v) in E (sorted):
        if FIND(u) ≠ FIND(v):    // Different components
            MST = MST ∪ {(u, v)}
            UNION(u, v)          // Merge components
    
    return MST
```

### Time Complexity
| Step | Time |
|------|------|
| Sort edges | O(E log E) |
| Union-Find operations | O(E α(V)) ≈ O(E) |
| **Total** | **O(E log E)** |

### Example
```
Graph:
    A ---4--- B
    |        /|
    6      3  2
    |    /    |
    C --1--- D

Edges sorted: (C,D)=1, (B,D)=2, (B,C)=3, (A,B)=4, (A,C)=6

MST construction:
1. Add (C,D)=1 → No cycle
2. Add (B,D)=2 → No cycle  
3. Add (B,C)=3 → CYCLE (skip)
4. Add (A,B)=4 → No cycle
5. MST has 3 edges (V-1), done!

MST: A-B-D-C with total weight = 7
```

### When to Use
- Sparse graphs (E ≈ V)
- When edges are already sorted or easy to sort
- When you need all MST edges at once

---

## 2. Prim's Algorithm (MST)

### Purpose
Find the **Minimum Spanning Tree (MST)** starting from an arbitrary vertex.

### Key Idea
Grow MST from a single vertex by **always adding the minimum weight edge** connecting MST to a non-MST vertex.

### Algorithm Steps
1. Start with any vertex in MST
2. Use priority queue to track edges crossing MST boundary
3. Repeatedly:
   - Extract minimum weight edge from queue
   - If connected vertex not in MST, add it
   - Add its edges to priority queue
4. Stop when all vertices in MST

### Pseudocode
```
PRIM(G, start):
    MST = {start}
    PQ = edges from start
    
    while MST ≠ V:
        (u, v, w) = EXTRACT-MIN(PQ)
        
        if v ∉ MST:
            MST = MST ∪ {v}
            Add edge (u,v) to result
            
            for each neighbor (v, x, w') of v:
                if x ∉ MST:
                    INSERT(PQ, (v, x, w'))
    
    return MST edges
```

### Time Complexity
| Implementation | Time |
|----------------|------|
| Array | O(V²) |
| Binary heap | O((V + E) log V) = O(E log V) |
| Fibonacci heap | O(E + V log V) |

### Example
```
Graph:
    A ---4--- B
    |        /|
    6      3  2
    |    /    |
    C --1--- D

Start from A:

Step 1: MST = {A}
        PQ = [(A,B,4), (A,C,6)]

Step 2: Extract (A,B,4), add B
        MST = {A, B}
        PQ = [(A,C,6), (B,C,3), (B,D,2)]

Step 3: Extract (B,D,2), add D
        MST = {A, B, D}
        PQ = [(A,C,6), (B,C,3), (C,D,1)]

Step 4: Extract (C,D,1), add C via D
        MST = {A, B, D, C}
        Done!

MST: A-B, B-D, D-C with total weight = 7
```

### Kruskal vs Prim

| Aspect | Kruskal | Prim |
|--------|---------|------|
| Approach | Edge-based | Vertex-based |
| Data Structure | Union-Find | Priority Queue |
| Best for | Sparse graphs | Dense graphs |
| Time | O(E log E) | O(E log V) |
| Builds | Forest → Tree | Single tree grows |

---

## 3. Dijkstra's Algorithm (Shortest Path)

### Purpose
Find **shortest path from source to all vertices** in a graph with **non-negative edge weights**.

### Key Idea
Greedy approach: always process the vertex with minimum known distance, then relax its edges.

### Algorithm Steps
1. Initialize: distance[source] = 0, all others = ∞
2. Use priority queue with (distance, vertex) pairs
3. Repeatedly:
   - Extract vertex with minimum distance
   - For each neighbor: if path through current vertex is shorter, update distance
   - Decrease key in priority queue if updated
4. Stop when queue empty

### Pseudocode
```
DIJKSTRA(G, source):
    dist[v] = ∞ for all v
    dist[source] = 0
    PQ = all vertices with their distances
    
    while PQ not empty:
        u = EXTRACT-MIN(PQ)
        
        for each neighbor v of u:
            if dist[u] + w(u,v) < dist[v]:
                dist[v] = dist[u] + w(u,v)
                DECREASE-KEY(PQ, v, dist[v])
                parent[v] = u
    
    return dist[], parent[]
```

### Time Complexity
| Implementation | Time |
|----------------|------|
| Array | O(V²) |
| Binary heap | O((V + E) log V) |
| Fibonacci heap | O(E + V log V) |

### Example
```
Graph:
    A ---4--- B
    |        /|
    2      3  1
    |    /    |
    C --7--- D

Source: A

Initial: dist = [A:0, B:∞, C:∞, D:∞]

Process A:
  dist[B] = min(∞, 0+4) = 4
  dist[C] = min(∞, 0+2) = 2
  dist = [A:0, B:4, C:2, D:∞]

Process C (min dist):
  dist[D] = min(∞, 2+7) = 9
  dist = [A:0, B:4, C:2, D:9]

Process B (min dist):
  dist[D] = min(9, 4+1) = 5 ✓
  dist = [A:0, B:4, C:2, D:5]

Process D: No updates

Final distances: A→A:0, A→B:4, A→C:2, A→D:5
```

### Limitation
**Cannot handle negative edge weights!** Will give incorrect results.

---

## 4. Bellman-Ford Algorithm (Shortest Path)

### Purpose
Find **shortest path from source to all vertices**, **handles negative edge weights**. Can detect negative cycles.

### Key Idea
Relax ALL edges V-1 times. Each iteration guarantees shortest paths of increasing length are found.

### Algorithm Steps
1. Initialize: distance[source] = 0, all others = ∞
2. Repeat V-1 times:
   - For each edge (u, v):
     - If dist[u] + w(u,v) < dist[v], update dist[v]
3. Check for negative cycles:
   - If any edge can still be relaxed, negative cycle exists

### Pseudocode
```
BELLMAN_FORD(G, source):
    dist[v] = ∞ for all v
    dist[source] = 0
    
    // Relax all edges V-1 times
    for i = 1 to V-1:
        for each edge (u, v, w):
            if dist[u] + w < dist[v]:
                dist[v] = dist[u] + w
                parent[v] = u
    
    // Check for negative cycle
    for each edge (u, v, w):
        if dist[u] + w < dist[v]:
            return "Negative cycle detected"
    
    return dist[], parent[]
```

### Time Complexity
| Phase | Time |
|-------|------|
| V-1 iterations × E edges | O(V × E) |
| **Total** | **O(V × E)** |

### Example
```
Graph:
    A ---4---> B
    |         /|
    2       3  -2 (negative!)
    |     /    |
    C --7---→ D

Source: A

Initial: dist = [A:0, B:∞, C:∞, D:∞]

Iteration 1:
  (A,B): dist[B] = min(∞, 0+4) = 4
  (A,C): dist[C] = min(∞, 0+2) = 2
  (B,D): dist[D] = min(∞, 4+(-2)) = 2
  (C,D): dist[D] = min(2, 2+7) = 2
  dist = [A:0, B:4, C:2, D:2]

Iteration 2:
  (B,D): dist[D] = min(2, 4+(-2)) = 2 (no change)
  No updates this iteration
  
Converged! Final: A→A:0, A→B:4, A→C:2, A→D:2
```

### Negative Cycle Detection
```
Graph with negative cycle:
    A --1--> B
    ^       |
    |       v
    -3<-----C--2-->D

After V-1 iterations, check if relaxation still possible:
  If dist[C] + (-3) < dist[A], negative cycle exists!

Result: "Negative cycle detected"
```

### Dijkstra vs Bellman-Ford

| Aspect | Dijkstra | Bellman-Ford |
|--------|----------|--------------|
| Negative weights | ❌ No | ✅ Yes |
| Negative cycles | N/A | Can detect |
| Time | O(E log V) | O(V × E) |
| Approach | Greedy | Dynamic Programming |
| Best for | Non-negative weights | General case |

---

## 5. Comparison Summary

### Minimum Spanning Tree

| Algorithm | Time | Best Use |
|-----------|------|----------|
| Kruskal | O(E log E) | Sparse graphs, pre-sorted edges |
| Prim (heap) | O(E log V) | Dense graphs |

### Shortest Path

| Algorithm | Time | Negative Weights | Use Case |
|-----------|------|------------------|----------|
| Dijkstra | O(E log V) | ❌ No | GPS, networks (non-negative) |
| Bellman-Ford | O(V × E) | ✅ Yes | Currency arbitrage, general graphs |

### Quick Reference

```
Need MST?
  └─ Sparse graph? → Kruskal O(E log E)
  └─ Dense graph? → Prim O(E log V)

Need Shortest Path?
  └─ Non-negative weights? → Dijkstra O(E log V)
  └─ Has negative weights? → Bellman-Ford O(V×E)
  └─ Detect negative cycle? → Bellman-Ford O(V×E)
```

### Key Insights

1. **Kruskal** builds MST by edges, **Prim** by vertices
2. **Dijkstra** is greedy, **Bellman-Ford** is DP
3. **Dijkstra** cannot handle negative weights because once a vertex is processed, its distance is finalized
4. **Bellman-Ford** requires V-1 iterations because longest path without cycles has V-1 edges
5. Both MST algorithms produce same total weight, but may differ in edge selection