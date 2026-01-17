#include "backtracking.h"
#include <string.h>

// Variabile globale statice (vizibile doar în acest fișier)
static int min_k = INF;
static int best_sol[MAX_NODES];
static int current_sol[MAX_NODES];

// Funcția recursivă internă
static void bkt_solve(Graph *g, int k, bool *covered_nodes) {
    // Pruning
    if (k >= min_k) return;

    // Găsire prima muchie neacoperită
    int u = -1, v = -1;
    for (int i = 0; i < g->m; i++) {
        if (!covered_nodes[g->edges[i].u] && !covered_nodes[g->edges[i].v]) {
            u = g->edges[i].u;
            v = g->edges[i].v;
            break; 
        }
    }

    // Dacă nu mai sunt muchii neacoperite -> am găsit o soluție
    if (u == -1) {
        if (k < min_k) {
            min_k = k;
            memcpy(best_sol, current_sol, k * sizeof(int));
        }
        return;
    }

    // Ramura 1: Luăm u
    covered_nodes[u] = true;
    current_sol[k] = u;
    bkt_solve(g, k + 1, covered_nodes);
    covered_nodes[u] = false; // Backtrack

    // Ramura 2: Luăm v
    covered_nodes[v] = true;
    current_sol[k] = v;
    bkt_solve(g, k + 1, covered_nodes);
    covered_nodes[v] = false; // Backtrack
}

void run_backtracking(Graph *g) {
    bool *covered = (bool*)calloc(g->n, sizeof(bool));
    min_k = INF; // Resetăm pentru fiecare rulare nouă
    
    bkt_solve(g, 0, covered);

    // Notă: Timpul va fi măsurat în main.c, aici doar returnăm/salvăm rezultatul
    // Dar pentru consistență cu structura, o putem afișa aici sau în main. 
    // Voi folosi o variabilă externă sau return, dar pentru simplitate, afișez aici,
    // deși funcția de print cere timpul. Vom face un trick în main.
    
    // În acest design, funcția doar populează best_sol și min_k. 
    // Pentru a le accesa din main, am putea returna o structură, dar 
    // pentru temă vom afișa rezultatul folosind un helper.
    
    // Vom modifica puțin semnatura în main.
    free(covered);
}

// Helper pentru main ca să acceseze rezultatul
int get_bkt_result_size() { return min_k; }
int* get_bkt_result_nodes() { return best_sol; }