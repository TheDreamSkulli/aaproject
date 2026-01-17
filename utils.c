#include "utils.h"

Graph* createGraph(int n, int m) {
    Graph *g = (Graph*)malloc(sizeof(Graph));
    g->n = n;
    g->m = m;
    g->edges = (Edge*)malloc(m * sizeof(Edge));
    g->degree = (int*)calloc(n, sizeof(int));
    g->adj = (int**)malloc(n * sizeof(int*));
    g->adjSize = (int*)calloc(n, sizeof(int));
    
    for(int i = 0; i < n; i++) {
        g->adj[i] = (int*)malloc(n * sizeof(int)); // Alocare simplificată
    }
    return g;
}

void addEdge(Graph *g, int idx, int u, int v) {
    g->edges[idx].u = u;
    g->edges[idx].v = v;
    
    // Actualizare grade
    g->degree[u]++;
    g->degree[v]++;

    // Adăugare în liste de adiacență
    g->adj[u][g->adjSize[u]++] = v;
    g->adj[v][g->adjSize[v]++] = u;
}

void freeGraph(Graph *g) {
    if(g == NULL) return;
    for(int i = 0; i < g->n; i++) free(g->adj[i]);
    free(g->adj);
    free(g->adjSize);
    free(g->edges);
    free(g->degree);
    free(g);
}

void printSolution(const char* algo_name, int count, int *nodes, double time_taken) {
    printf("=== %s ===\n", algo_name);
    printf("Timp executie: %.6f secunde\n", time_taken);
    printf("Nr. noduri (Size): %d\n", count);
    printf("Noduri: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", nodes[i]);
    }
    printf("\n\n");
}