#include <stdio.h>
#include <limits.h>
#include <stdbool.h>
#define MAX_VERTICES 100
#define INF INT_MAX
void floydWarshall(int n, int graph[MAX_VERTICES][MAX_VERTICES], bool *hasNegativeCycle) {
    int dist[MAX_VERTICES][MAX_VERTICES];
        for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dist[i][j] = graph[i][j];
        }
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    if (dist[i][j] > dist[i][k] + dist[k][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }
    }
    *hasNegativeCycle = false;
    for (int i = 0; i < n; i++) {
        if (dist[i][i] < 0) {
            *hasNegativeCycle = true;
            break;
        }
    }
    if (!(*hasNegativeCycle)) {
        printf("Shortest distances between every pair of vertices:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][j] == INF) {
                    printf("INF\t");
                } else {
                    printf("%d\t", dist[i][j]);
                }
            }
            printf("\n");
        }
    }
}
int main() {
    int n;
    int graph[MAX_VERTICES][MAX_VERTICES];
    bool hasNegativeCycle;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);
    printf("Enter the adjacency matrix (%dx%d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
            if (i == j) {
                graph[i][j] = 0;
            }
            if (graph[i][j] == 0 && i != j) {
                graph[i][j] = INF;
            }
        }
    }
    floydWarshall(n, graph, &hasNegativeCycle);
    if (hasNegativeCycle) {
        printf("A negative weight cycle exists in the graph.\n");
    } else {
        printf("No negative weight cycles exist in the graph.\n");
    }
    return 0;
}
