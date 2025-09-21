#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#define MAX_VERTICES 100
void printPath(int parent[], int j) {
    if (parent[j] == -1) {
        return;
    }
    printPath(parent, parent[j]);
    printf("->%d", j + 1);
}
void dijkstra(int graph[MAX_VERTICES][MAX_VERTICES], int n, int start) {
    int dist[MAX_VERTICES];
    int visited[MAX_VERTICES] = {0};
    int parent[MAX_VERTICES];
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }
    dist[start] = 0;
    for (int count = 0; count < n - 1; count++) {
        int min_index = -1;
        int min_distance = INT_MAX;
        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[v] < min_distance) {
                min_distance = dist[v];
                min_index = v;
            }
        }
        visited[min_index] = 1;
        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[min_index][v] && dist[min_index] != INT_MAX &&
                dist[min_index] + graph[min_index][v] < dist[v]) {
                dist[v] = dist[min_index] + graph[min_index][v];
                parent[v] = min_index;
            }
        }
    }
    printf("Source Destination Cost Path\n");
    for (int i = 0; i < n; i++) {
        if (dist[i] == INT_MAX) {
            printf("%d %d %d -\n", start + 1, i + 1, -1);
        } else {
            printf("%d %d %d ", start + 1, i + 1, dist[i]);
            if (i != start) {
                printf("%d", start + 1);
                printPath(parent, i);
            }
            printf("\n");
        }
    }
}
int main() {
    FILE *file = fopen("inDiAdjMat1.dat", "r");
    if (!file) {
        fprintf(stderr, "Could not open file inDiAdjMat1.dat\n");
        return EXIT_FAILURE;
    }
    int n;
    fscanf(file, "%d", &n);
    int graph[MAX_VERTICES][MAX_VERTICES];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(file, "%d", &graph[i][j]);
        }
    }
    fclose(file);
    int start;
    printf("Enter the Source Vertex : ", n);
    scanf("%d", &start);
    start--; 
    if (start < 0 || start >= n) {
        fprintf(stderr, "Invalid starting vertex\n");
        return EXIT_FAILURE;
    }
    dijkstra(graph, n, start);
    return 0;
}