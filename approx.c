#include "approx.h"

void run_approx_edge(Graph *g, int *out_count, int *out_nodes) {
    bool *covered_nodes = (bool*)calloc(g->n, sizeof(bool));
    *out_count = 0;

    for (int i = 0; i < g->m; i++) {
        int u = g->edges[i].u;
        int v = g->edges[i].v;

        // Dacă muchia e neacoperită
        if (!covered_nodes[u] && !covered_nodes[v]) {
            // Luăm ambele capete
            covered_nodes[u] = true;
            out_nodes[(*out_count)++] = u;
            
            covered_nodes[v] = true;
            out_nodes[(*out_count)++] = v;
        }
    }
    free(covered_nodes);
}