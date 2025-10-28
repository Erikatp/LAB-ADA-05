#include <stdio.h>
#include <stdlib.h>

typedef int vertex;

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

static int cnt, pre[1000], indent = 0;

typedef struct
{
    vertex v;
    link next_adj;
} StackItem;

static StackItem stack[2000];
static int top = -1;

void STACKpush(StackItem item) { stack[++top] = item; }
StackItem STACKpop() { return stack[top--]; }
int STACKempty() { return top == -1; }

void print_indent()
{
    for (int i = 0; i < indent; i++)
        printf(". ");
}

void collect_and_sort(link head, vertex neighbors[], int *deg)
{
    *deg = 0;
    for (link a = head; a != NULL; a = a->next)
        neighbors[(*deg)++] = a->w;
    // Ordenamiento simple
    for (int i = 0; i < *deg - 1; i++)
        for (int j = i + 1; j < *deg; j++)
            if (neighbors[i] > neighbors[j])
            {
                vertex tmp = neighbors[i];
                neighbors[i] = neighbors[j];
                neighbors[j] = tmp;
            }
}

void dfsR_iterative(Graph G, vertex start)
{
    pre[start] = cnt++;
    StackItem item = {start, G->adj[start]};
    STACKpush(item);

    indent++;
    printf("%d dfsR(G,%d)\n", start, start);

    while (!STACKempty())
    {
        StackItem curr = STACKpop();
        vertex v = curr.v;
        link a = curr.next_adj;

        if (a != NULL)
        {
            StackItem next = {v, a->next};
            STACKpush(next);

            vertex neighbors[100];
            int deg;
            collect_and_sort(G->adj[v], neighbors, &deg);
            for (int i = 0; i < deg; i++)
            {
                vertex w = neighbors[i];
                if (pre[w] == -1)
                {
                    print_indent();
                    printf("%d-%d dfsR(G,%d)\n", v, w, w);
                    pre[w] = cnt++;
                    StackItem child = {w, G->adj[w]};
                    STACKpush(child);
                }
                else
                {
                    print_indent();
                    printf("%d-%d\n", v, w);
                }
            }
        }
        else
        {
            indent--;
            print_indent();
            printf("%d\n", v);
        }
    }
}

void GRAPHdfs(Graph G)
{
    cnt = 0;
    for (vertex v = 0; v < G->V; ++v)
        pre[v] = -1;
    for (vertex v = 0; v < G->V; ++v)
        if (pre[v] == -1)
            dfsR_iterative(G, v);
}

int main()
{
    Graph G = GRAPHinit(10);
    int edges[][2] = {{0, 5}, {0, 6}, {1, 4}, {2, 5}, {2, 6}, {2, 9}, {3, 7}, {3, 8}, {4, 6}, {4, 9}, {5, 2}, {6, 4}, {7, 8}};
    int n = sizeof(edges) / sizeof(edges[0]);
    for (int i = 0; i < n; i++)
        GRAPHinsertE(G, edges[i][0], edges[i][1]);

    printf("=== RASTREO DE GRAPHdfs() ===\n");
    GRAPHdfs(G);

    printf("\nVector pre[] final:\n");
    for (int v = 0; v < G->V; v++)
        printf("pre[%d] = %d\n", v, pre[v]);

    return 0;
}
