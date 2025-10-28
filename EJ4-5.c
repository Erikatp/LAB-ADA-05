#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int vertex;

// --- Lista de adyacencia ---
typedef struct node *link;
struct node
{
    vertex w;
    link next;
};

typedef struct
{
    int V;
    link *adj;
} *Graph;

// --- Inicializar grafo ---
Graph GRAPHinit(int V)
{
    Graph G = malloc(sizeof *G);
    G->V = V;
    G->adj = malloc(V * sizeof(link));
    for (vertex v = 0; v < V; ++v)
        G->adj[v] = NULL;
    return G;
}

void GRAPHinsertE(Graph G, vertex v, vertex w)
{
    link a;
    for (a = G->adj[v]; a != NULL; a = a->next)
        if (a->w == w)
            return;
    a = malloc(sizeof *a);
    a->w = w;
    a->next = G->adj[v];
    G->adj[v] = a;

    a = malloc(sizeof *a);
    a->w = v;
    a->next = G->adj[w];
    G->adj[w] = a;
}

static int cnt, pre[1000];
static int indent = 0;

void print_indent()
{
    for (int i = 0; i < indent; i++)
        printf(". ");
}

void dfsR(Graph G, vertex v)
{
    indent++;
    print_indent();
    printf("dfsR(G,%d)\n", v);
    pre[v] = cnt++;

    int deg = 0;
    int neighbors[100];
    for (link a = G->adj[v]; a != NULL; a = a->next)
    {
        neighbors[deg++] = a->w;
    }

    for (int i = 0; i < deg - 1; i++)
        for (int j = i + 1; j < deg; j++)
            if (neighbors[i] > neighbors[j])
            {
                int tmp = neighbors[i];
                neighbors[i] = neighbors[j];
                neighbors[j] = tmp;
            }

    for (int i = 0; i < deg; i++)
    {
        vertex w = neighbors[i];
        print_indent();
        printf("%d-%d", v, w);
        if (pre[w] == -1)
        {
            printf(" dfsR(G,%d)\n", w);
            dfsR(G, w);
        }
        else
        {
            printf("\n");
        }
    }

    indent--;
    print_indent();
    printf("%d\n", v);
}

void GRAPHdfs(Graph G)
{
    cnt = 0;
    for (vertex v = 0; v < G->V; ++v)
        pre[v] = -1;
    for (vertex v = 0; v < G->V; ++v)
        if (pre[v] == -1)
        {
            printf("%d dfsR(G,%d)\n", v, v);
            indent = 0;
            dfsR(G, v);
        }
}

Graph readGraphFromFile(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        perror("Error al abrir archivo");
        exit(1);
    }

    int V;
    fscanf(f, "%d", &V);
    Graph G = GRAPHinit(V);

    char line[256];
    for (int i = 0; i < V; i++)
    {
        if (!fgets(line, sizeof(line), f))
            break;
        char *token = strtok(line, " \n");
        if (!token)
            continue;
        int v = atoi(token);
        while ((token = strtok(NULL, " \n")) != NULL)
        {
            int w = atoi(token);
            GRAPHinsertE(G, v, w);
        }
    }

    fclose(f);
    return G;
}

int main()
{
    Graph G = readGraphFromFile("graphfile.txt");

    printf("=== RASTREO DE GRAPHdfs() ===\n");
    GRAPHdfs(G);

    printf("\nVector pre[] final:\n");
    for (int v = 0; v < G->V; v++)
        printf("pre[%d] = %d\n", v, pre[v]);

    return 0;
}
