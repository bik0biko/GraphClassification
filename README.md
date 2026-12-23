# Graph Classifier & Bipartite Verifier

**Course:** ECE2401 Discrete Mathematics - Final Course Project (Task 3)
**Project:** Constructing Networks: The Fundamentals and Classification of Graphs
**Instructor:** Prof. Dr. Hossameldin Hassan
**File:** `main.cpp`

## What it does

The program reads a graph from the user and then:

1. **Classifies** it: Simple Graph, Multigraph, Pseudograph, Simple Directed Graph, Directed Multigraph or Mixed Graph (Lecture 10, classification matrix).
2. **Computes degrees** (degree, in-degree, out-degree), flags isolated and pendant vertices, and verifies the **Handshaking Theorem** (sum of degrees = 2|E|).
3. **Tests the bipartite condition** with the 2-Coloring algorithm and prints the two vertex sets V1 and V2, or the edges that break the rule.
4. **Recognizes special graphs:** complete Kn, cycle Cn, wheel Wn and complete bipartite Km,n.

## How to compile and run

```
c++ -o main main.cpp
./main
```

On Windows the second line is `main.exe`.

## How to use it

The program asks for three things:

1. The number of vertices (1 to 50). Vertices are numbered 1, 2, 3, ...
2. The number of edges (0 to 200).
3. One line per edge in the form `u v type`:
   - `U` = undirected edge between u and v
   - `D` = directed edge from u to v

A loop is an edge where u and v are the same, for example `2 2 U`.
An invalid edge (vertex out of range or a type other than U/D) is rejected and asked for again.

### Example

Input (7 vertices, 12 edges; the "tangled" graph from lecture slide 34):

```
7
12
1 7 U
1 6 U
1 5 U
1 3 U
2 7 U
2 6 U
2 5 U
2 3 U
4 7 U
4 6 U
4 5 U
4 3 U
```

Key results printed:

```
Classification     : Simple Graph
Sum of degrees = 24,  2|E| = 24  -> Handshaking Theorem VERIFIED
Result: BIPARTITE (no edge joins two vertices of the same color)
V1 = { v1 v2 v4 }
V2 = { v3 v5 v6 v7 }
-> Complete bipartite K3,4  (3 x 4 = 12 edges)
```

## How the code is organized

| Part | Purpose |
|------|---------|
| `struct Edge` | One edge: endpoints `u`, `v`, a type (`U`/`D`) and a `next` pointer |
| `addEdge()` | Adds an edge to the end of the linked list (created with `new`) |
| `sameConnection()` | Checks whether two edges join the same vertices (to detect multiple edges) |
| `countComponents()` | Counts connected pieces of the graph (used for the cycle and wheel tests) |
| `main()` | Input, then Steps 1 to 4 above, then cleanup (`delete`) |

## Notes

- Libraries used: `<cstdio>` and `<new>` only.
- Graphs are stored as a linked list of edges, so loops and repeated edges are kept and can be detected.
- Special graph recognition (Step 4) applies only to simple undirected graphs.
- A graph with a loop is never bipartite.
- For a directed graph, the bipartite test ignores edge direction.
