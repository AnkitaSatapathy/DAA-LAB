#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#define MAX_VERTICES 100
typedef struct {
    int start;
    int end;
    int weight;
} Edge;
typedef struct {
    Edge edges[MAX_VERTICES * MAX_VERTICES];
    int edgeCount;
} Graph;
void addEdge(Graph *graph, int start, int end, int weight) {
    graph->edges[graph->edgeCount].start = start;
    graph->edges[graph->edgeCount].end = end;
    graph->edges[graph->edgeCount].weight = weight;
    graph->edgeCount++;
}
void dijkstra(Graph *graph, int n, int start, int target) {
    int dist[MAX_VERTICES];
    int prev[MAX_VERTICES];
    int visited[MAX_VERTICES] = {0};
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        prev[i] = -1;
    }
    dist[start] = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIndex = -1;
        int minDist = INT_MAX;
        for (int j = 0; j < n; j++) {
            if (!visited[j] && dist[j] < minDist) {
                minDist = dist[j];
                minIndex = j;
            }
        }
        visited[minIndex] = 1;
        for (int j = 0; j < graph->edgeCount; j++) {
            if (graph->edges[j].start == minIndex) {
                int neighbor = graph->edges[j].end;
                int weight = graph->edges[j].weight;
                if (dist[minIndex] + weight < dist[neighbor]) {
                    dist[neighbor] = dist[minIndex] + weight;
                    prev[neighbor] = minIndex;
                }
            }
        }
    }
    if (dist[target] == INT_MAX) {
        printf("There is no path from vertex %d to vertex %d.\n", start, target);
        return;
    }
    printf("Minimum cost from vertex %d to vertex %d: %d\n", start, target, dist[target]);
    int path[MAX_VERTICES];
    int pathIndex = 0;
    for (int at = target; at != -1; at = prev[at]) {
        path[pathIndex++] = at;
    }
    printf("Path: ");
    for (int i = pathIndex - 1; i >= 0; i--) {
        printf("%d ", path[i]);
    }
    printf("\n");
}
int main() {
    int n; 
    Graph graph = { .edgeCount = 0 };
    printf("Enter the number of vertices: ");
    scanf("%d", &n);
    int start, end, weight;
    printf("Enter edges (start, end, weight), enter -1 -1 -1 to stop:\n");
    while (1) {
        scanf("%d %d %d", &start, &end, &weight);
        if (start == -1 && end == -1 && weight == -1) break;
        addEdge(&graph, start, end, weight);
    }
    int startVertex, targetVertex;
    printf("Enter start vertex (0 to %d): ", n - 1);
    scanf("%d", &startVertex);
    printf("Enter target vertex (0 to %d): ", n - 1);
    scanf("%d", &targetVertex);
    dijkstra(&graph, n, startVertex, targetVertex);
    return 0;
}
