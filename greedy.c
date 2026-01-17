#include "greedy.h"

void run_greedy_degree(Graph *g, int *out_count, int *out_nodes) {
    int *current_degree = (int*)malloc(g->n * sizeof(int));
    bool *removed_nodes = (bool*)calloc(g->n, sizeof(bool));
    
    for(int i=0; i<g->n; i++) current_degree[i] = g->degree[i];

    *out_count = 0;
    
    // Ținem evidența muchiilor "șterse"
    bool *edge_removed = (bool*)calloc(g->m, sizeof(bool));
    int edges_left = g->m;

    while (edges_left > 0) {
        int max_d = -1;
        int best_node = -1;

        // 1. Alegem nodul cu grad maxim
        for (int i = 0; i < g->n; i++) {
            if (!removed_nodes[i]) {
                if (current_degree[i] > max_d) {
                    max_d = current_degree[i];
                    best_node = i;
                }
            }
        }

        if (best_node == -1 || max_d == 0) break;

        // 2. Adăugăm în soluție
        out_nodes[(*out_count)++] = best_node;
        removed_nodes[best_node] = true;

        // 3. Actualizăm gradele vecinilor
        // Trebuie să marcăm muchiile incidente ca șterse
        for (int e = 0; e < g->m; e++) {
            if (!edge_removed[e]) {
                if (g->edges[e].u == best_node || g->edges[e].v == best_node) {
                    edge_removed[e] = true;
                    edges_left--;
                    
                    int other = (g->edges[e].u == best_node) ? g->edges[e].v : g->edges[e].u;
                    if (!removed_nodes[other]) {
                        current_degree[other]--;
                    }
                }
            }
        }
    }

    free(current_degree);
    free(removed_nodes);
    free(edge_removed);
}