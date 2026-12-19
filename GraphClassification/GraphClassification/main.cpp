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
	int n = 0, m = 0;

    printf("Enter number of vertices and edges: ");
	scanf("%d %d", &n, &m);
	for (int i = 1; i <= m; i++) {
		int u, v;
		char t;
        printf("Enter edge %d (u v type): ", i + 1);
		scanf("%d %d %c", &u, &v, &t);
		addEdge(u, v, t);
	}
	// Check for multiple edges
	for (Edge* e1 = head; e1 != 0; e1 = e1->next) {
		for (Edge* e2 = e1->next; e2 != 0; e2 = e2->next) {
			if (sameConnection(e1, e2)) {
				printf("NO\n");
				return 0;
			}
		}
	}
	// Check connectivity
	int components = countComponents(0);
	if (components > 1) {
		printf("NO\n");
		return 0;
	}
	printf("YES\n");
	return 0;
}