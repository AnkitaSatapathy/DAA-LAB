#include <stdio.h>
#include <stdlib.h>

typedef struct Edge {
    int u, v, weight;
} Edge;

int find(int parent[], int i) {
    if (parent[i] != i)
        parent[i] = find(parent, parent[i]);
    return parent[i];
}

void Union(int parent[], int rank[], int x, int y) {
    int xroot = find(parent, x);
    int yroot = find(parent, y);

    if (rank[xroot] < rank[yroot])
        parent[xroot] = yroot;
    else if (rank[xroot] > rank[yroot])
        parent[yroot] = xroot;
    else {
        parent[yroot] = xroot;
        rank[xroot]++;
    }
}

int cmpfunc(const void* a, const void* b) {
    Edge* edge1 = (Edge*)a;
    Edge* edge2 = (Edge*)b;
    return edge1->weight - edge2->weight;
}

void kruskal(Edge edges[], int vertices, int edges_count) {
    Edge result[vertices - 1];
    int result_index = 0;

    qsort(edges, edges_count, sizeof(Edge), cmpfunc);

    int* parent = (int*)malloc(vertices * sizeof(int));
    int* rank = (int*)calloc(vertices, sizeof(int));

    for (int i = 0; i < vertices; i++)
        parent[i] = i;

    for (int i = 0; i < edges_count; i++) {
        int u = find(parent, edges[i].u);
        int v = find(parent, edges[i].v);

        if (u != v) {
            result[result_index++] = edges[i];
            Union(parent, rank, u, v);
        }
    }

    printf("Edge Cost\n");
    int total_weight = 0;
    for (int i = 0; i < result_index; i++) {
        printf("%d--%d %d\n", result[i].u, result[i].v, result[i].weight);
        total_weight += result[i].weight;
    }
    printf("\nTotal Weight of the Spanning Tree: %d\n", total_weight);

    free(parent);
    free(rank);
}

int main() {
    int vertices, edges_count;
    scanf("%d %d", &vertices, &edges_count);

    Edge edges[edges_count];
    for (int i = 0; i < edges_count; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].weight);
    }

    kruskal(edges, vertices, edges_count);

    return 0;
}