#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 50000 // Ajustează dacă testele sunt uriașe
#define INF 999999

// Structura Muchie
typedef struct {
    int u, v;
} Edge;

// Structura Graf
typedef struct {
    int n;          // Număr noduri
    int m;          // Număr muchii
    Edge *edges;    // Vector de muchii (util pt iterare liniară)
    int *degree;    // Vector de grade
    int **adj;      // Liste de adiacență
    int *adjSize;   // Mărimea fiecărei liste
} Graph;

// Prototipuri funcții
Graph* createGraph(int n, int m);
void addEdge(Graph *g, int idx, int u, int v);
void freeGraph(Graph *g);
void printSolution(const char* algo_name, int count, int *nodes, double time_taken);

#endif