#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Pentru măsurarea timpului

#include "utils.h"
#include "backtracking.h"
#include "greedy.h"
#include "approx.h"

// Declarații externe din backtracking.c (pentru a prelua rezultatul)
extern int get_bkt_result_size();
extern int* get_bkt_result_nodes();

int main() {
    int n, m;
    
    // Verificăm citirea
    if (scanf("%d %d", &n, &m) != 2) {
        fprintf(stderr, "Eroare la citirea N si M\n");
        return 1;
    }

    Graph *g = createGraph(n, m);

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(g, i, u, v);
    }

    printf("Analiza Vertex Cover pentru N=%d, M=%d\n", n, m);
    printf("----------------------------------------\n");

    clock_t start, end;
    double cpu_time_used;
    
    // Buffere pentru rezultate
    int sol_nodes[MAX_NODES];
    int sol_count = 0;

    // --- 1. Rulare Backtracking ---
    // Doar dacă graful e mic (ex: < 50 noduri), altfel durează etern
    if (n <= 60) {
        start = clock();
        run_backtracking(g);
        end = clock();
        cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
        
        printSolution("Backtracking (Exact)", get_bkt_result_size(), get_bkt_result_nodes(), cpu_time_used);
    } else {
        printf("=== Backtracking ===\nSkipped (N prea mare)\n\n");
    }

    // --- 2. Rulare Greedy ---
    start = clock();
    run_greedy_degree(g, &sol_count, sol_nodes);
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    
    printSolution("Greedy (Max Degree)", sol_count, sol_nodes, cpu_time_used);

    // --- 3. Rulare Approx 2 ---
    start = clock();
    run_approx_edge(g, &sol_count, sol_nodes);
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    
    printSolution("Edge Matching (2-Approx)", sol_count, sol_nodes, cpu_time_used);

    freeGraph(g);
    return 0;
}
