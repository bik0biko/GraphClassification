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

    printf("\n--------------------------------------------------------------\n");
    printf(" GIVEN GRAPH\n");
    printf("--------------------------------------------------------------\n");
    printf("V = { ");
    for (int i = 1; i <= n; i++) printf("v%d%s", i, i < n ? ", " : " ");
    printf("}\n|V| = %d   |E| = %d\nE = { ", n, m);
    for (Edge* e = head; e != 0; e = e->next) {
        if (e->type == 'D') printf("(%d,%d) ", e->u, e->v);
        else                printf("{%d,%d} ", e->u, e->v);
    }
    printf("}\n");

    // ------------------------------------- 2. CLASSIFICATION (Matrix) ----
    bool hasU = false, hasD = false, hasLoop = false, hasMulti = false;
    for (Edge* e = head; e != 0; e = e->next) {
        if (e->type == 'U') hasU = true; else hasD = true;
        if (e->u == e->v) hasLoop = true;
        for (Edge* f = e->next; f != 0; f = f->next)
            if (sameConnection(e, f)) hasMulti = true;
    }

    const char* kind;
    if (hasU && hasD)       kind = "Mixed Graph";
    else if (!hasD) {
        if (hasLoop)        kind = "Pseudograph";
        else if (hasMulti)  kind = "Multigraph";
        else                kind = "Simple Graph";
    }
    else {
        if (hasLoop)        kind = "Directed Pseudograph (directed edges + loops)";
        else if (hasMulti)  kind = "Directed Multigraph";
        else                kind = "Simple Directed Graph";
    }
    bool isSimpleUndirected = (!hasD && !hasLoop && !hasMulti);

    printf("\n--------------------------------------------------------------\n");
    printf(" STEP 1: GRAPH CLASSIFICATION\n");
    printf("--------------------------------------------------------------\n");
    printf("Edge types present : %s\n",
        (hasU && hasD) ? "Both (undirected + directed)" :
        hasD ? "Directed" : "Undirected");
    printf("Multiple edges     : %s\n", hasMulti ? "YES" : "NO");
    printf("Loops              : %s\n", hasLoop ? "YES" : "NO");
    printf("Classification     : %s\n", kind);

    // ---------------------------------------- 3. DEGREES & HANDSHAKING ----
    int* deg = new int[n + 1];
    int* indeg = new int[n + 1];
    int* outdeg = new int[n + 1];
    for (int i = 1; i <= n; i++) deg[i] = indeg[i] = outdeg[i] = 0;
    for (Edge* e = head; e != 0; e = e->next) {
        if (e->u == e->v) deg[e->u] += 2;      // a loop adds exactly 2
        else { deg[e->u]++; deg[e->v]++; }
        if (e->type == 'D') { outdeg[e->u]++; indeg[e->v]++; }
    }

    printf("\n--------------------------------------------------------------\n");
    printf(" STEP 2: DEGREES AND THE HANDSHAKING THEOREM\n");
    printf("--------------------------------------------------------------\n");
    if (hasD) printf("Vertex   deg   in-deg   out-deg   Note\n");
    else      printf("Vertex   deg   Note\n");
    int sumDeg = 0, sumIn = 0, sumOut = 0;
    for (int i = 1; i <= n; i++) {
        sumDeg += deg[i]; sumIn += indeg[i]; sumOut += outdeg[i];
        const char* note = "";
        if (deg[i] == 0) note = "Isolated vertex";
        else if (deg[i] == 1) note = "Pendant vertex";
        if (hasD) printf("%-8d %-5d %-8d %-9d %s\n", i, deg[i], indeg[i], outdeg[i], note);
        else      printf("%-8d %-5d %s\n", i, deg[i], note);
    }
    printf("Sum of degrees = %d,  2|E| = %d  -> Handshaking Theorem %s\n",
        sumDeg, 2 * m, sumDeg == 2 * m ? "VERIFIED" : "FAILED");
    if (hasD && !hasU)
        printf("Sum in-deg = %d, Sum out-deg = %d, |E| = %d -> Directed relation %s\n",
            sumIn, sumOut, m, (sumIn == m && sumOut == m) ? "VERIFIED" : "FAILED");
}