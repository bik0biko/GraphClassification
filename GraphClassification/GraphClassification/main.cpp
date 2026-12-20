#include <cstdio>
#include <new>

// ---------------------------------------------------------------- data ----
struct Edge {
    int u, v;      // endpoints (vertices are numbered 1..n)
    char type;     // 'U' = undirected {u,v}   'D' = directed (u,v)
    Edge* next;    // next edge in the linked list
};

Edge* head = 0;    // first edge of the list
Edge* tail = 0;    // last edge of the list
int n = 0;         // number of vertices
int m = 0;         // number of edges

void addEdge(int u, int v, char t) {
    Edge* e = new Edge;
    e->u = u;
    e->v = v;
    e->type = t;
    e->next = 0;
    head == 0 ? head = e : tail->next = e;
    tail = e;
    m++;
}

// Two edges join "the same two vertices" (used to detect multiple edges).
// Two directed edges must also have the same direction.
bool sameConnection(Edge* a, Edge* b) {
    if (a->type == 'D' && b->type == 'D') {
        if (a->u == b->u && a->v == b->v)
            return true;
    }
    else if ((a->u == b->u && a->v == b->v) || (a->u == b->v && a->v == b->u))
        return true;
    else
        return false;
}

// Number of connected components (direction ignored); vertex 'skip' is ignored.
int countComponents(int skip) {
    int* lab = new int[n + 1];
    for (int i = 1; i <= n; i++) lab[i] = i;
    bool changed = true;
    while (changed) {
        changed = false;
        for (Edge* e = head; e != 0; e = e->next) {
            if (e->u == skip || e->v == skip) continue;
            int a = lab[e->u], b = lab[e->v];
            if (a < b) { lab[e->v] = a; changed = true; }
            else if (b < a) { lab[e->u] = b; changed = true; }
        }
    }
    int count = 0;
    for (int i = 1; i <= n; i++)
        if (i != skip && lab[i] == i) count++;
    delete[] lab;
    return count;
}

int main() {
    printf("==============================================================\n");
    printf("  ECE2401 - Graph Classifier & Bipartite Verifier\n");
    printf("==============================================================\n");

    // ------------------------------------------------------- 1. INPUT ----
    printf("Enter number of vertices (1-50): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 50) {
        printf("Invalid number of vertices.\n");
        return 1;
    }
    int wanted;
    printf("Enter number of edges (0-200): ");
    if (scanf("%d", &wanted) != 1 || wanted < 0 || wanted > 200) {
        printf("Invalid number of edges.\n");
        return 1;
    }
    printf("Enter each edge as:  u v type   (type U = undirected, D = directed u->v)\n");
    for (int i = 1; i <= wanted; i++) {
        int u, v;
        char t;
        printf("  Edge %d: ", i);
        if (scanf("%d %d %c", &u, &v, &t) != 3) {
            printf("Input ended early.\n");
            return 1;
        }
        if (t == 'u') t = 'U';
        if (t == 'd') t = 'D';
        if (u < 1 || u > n || v < 1 || v > n || (t != 'U' && t != 'D')) {
            printf("  Invalid edge, please enter it again.\n");
            i--;
            continue;
        }
        addEdge(u, v, t);
    }
}