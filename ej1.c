#include <stdio.h>
#include <stdlib.h>

#define MAXV 1000

typedef struct node *link;
struct node {
    int w;
    link next;
};

typedef struct {
    int V;
    link *adj;
} *Graph;

int cnt;
int pre[MAXV];

Graph GRAPHinit(int V) {
    Graph G = malloc(sizeof(*G));
    G->V = V;
    G->adj = malloc(V * sizeof(link));
    for (int v = 0; v < V; v++)
        G->adj[v] = NULL;
    return G;
}

link NEW(int w, link next) {
    link a = malloc(sizeof(*a));
    a->w = w;
    a->next = next;
    return a;
}

void GRAPHinsertE(Graph G, int v, int w) {
    G->adj[v] = NEW(w, G->adj[v]);
}

static void dfsR(Graph G, int v) {
    pre[v] = cnt++;
    for (link a = G->adj[v]; a != NULL; a = a->next) {
        int w = a->w;
        if (pre[w] == -1)
            dfsR(G, w);
    }
}

void GRAPHdfs(Graph G) {
    cnt = 0;
    for (int v = 0; v < G->V; v++)
        pre[v] = -1;
    for (int v = 0; v < G->V; v++)
        if (pre[v] == -1)
            dfsR(G, v);
}

int main(void) {
    //Grafo sin arcos 
    printf("\na) Grafo sin arcos (A = 0)\n");
    Graph G1 = GRAPHinit(5);
    GRAPHdfs(G1);

    printf("Grafo: V=%d, A=0\n", G1->V);
    printf("Resultado: pre[] = ");
    for (int i = 0; i < G1->V; i++)
        printf("%d ", pre[i]);
    printf("\n");

    //Grafo con un vértice
    printf("\n\nb) Grafo con un vértice (V = 1)\n");
    Graph G2 = GRAPHinit(1);
    GRAPHdfs(G2);

    printf("Grafo: V=%d\n", G2->V);
    printf("Resultado: pre[0] = %d\n", pre[0]);

    return 0;
}
