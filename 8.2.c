#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#define MAX_VERTICES 100
typedef struct {
    int to;
    int weight;
} Edge;
typedef struct {
    Edge edges[MAX_VERTICES][MAX_VERTICES];
    int edgeCount[MAX_VERTICES];
} Graph;
void addEdge(Graph *graph, int from, int to, int weight) {
    graph->edges[from][graph->edgeCount[from]].to = to;
    graph->edges[from][graph->edgeCount[from]].weight = weight;
    graph->edgeCount[from]++;
}
void topologicalSortUtil(int v, int visited[], int stack[], int *stackIndex, Graph *graph) {
    visited[v] = 1;
    for (int i = 0; i < graph->edgeCount[v]; i++) {
        int nextVertex = graph->edges[v][i].to;
        if (!visited[nextVertex]) {
            topologicalSortUtil(nextVertex, visited, stack, stackIndex, graph);
        }
    }
    stack[(*stackIndex)++] = v;
}
void longestPathInDAG(Graph *graph, int n) {
    int visited[MAX_VERTICES] = {0};
    int stack[MAX_VERTICES];
    int stackIndex = 0;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            topologicalSortUtil(i, visited, stack, &stackIndex, graph);
        }
    }
    int dist[MAX_VERTICES];
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MIN;
    }
    dist[0] = 0; 
    while (stackIndex > 0) {
        int u = stack[--stackIndex];
        if (dist[u] != INT_MIN) { 
            for (int i = 0; i < graph->edgeCount[u]; i++) {
                int v = graph->edges[u][i].to;
                int weight = graph->edges[u][i].weight;
                if (dist[u] + weight > dist[v]) {
                    dist[v] = dist[u] + weight;
                }
            }
        }
    }
    int longestPath = INT_MIN;
    for (int i = 0; i < n; i++) {
        if (dist[i] > longestPath) {
            longestPath = dist[i];
        }
    }
    if (longestPath == INT_MIN) {
        printf("There is no path in the DAG.\n");
    } else {
        printf("The length of the longest path in the DAG is: %d\n", longestPath);
    }
}
int main() {
    int n; 
    Graph graph = { .edgeCount = {0} };
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    int from, to, weight;
    printf("Enter edges (from, to, weight), enter -1 -1 -1 to stop:\n");
    while (1) {
        scanf("%d %d %d", &from, &to, &weight);
        if (from == -1 && to == -1 && weight == -1) break;
        addEdge(&graph, from, to, weight);
    }
    longestPathInDAG(&graph, n);
    return 0;
}
