#include <stdio.h>
#include <limits.h>
#define MAX_VERTICES 100
int main() {
    int n;
    int adj[MAX_VERTICES][MAX_VERTICES];
    int start, target;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter the adjacency matrix (%dx%d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }
    printf("Enter start vertex (0 to %d): ", n - 1);
    scanf("%d", &start);
    printf("Enter target vertex (0 to %d): ", n - 1);
    scanf("%d", &target);
    int cost[MAX_VERTICES];
    for (int i = 0; i < n; i++) {
        cost[i] = INT_MAX; 
    }
    cost[target] = 0; 
    for (int i = target; i >= 0; i--) {
        for (int j = 0; j < n; j++) {
            if (adj[i][j] > 0 && cost[j] != INT_MAX) { 
                int newCost = adj[i][j] + cost[j];
                if (newCost < cost[i]) {
                    cost[i] = newCost;
                }
            }
        }
    }
    if (cost[start] == INT_MAX) {
        printf("There is no path from vertex %d to vertex %d.\n", start, target);
    } else {
        printf("The minimum cost from vertex %d to vertex %d is: %d\n", start, target, cost[start]);
    }
    return 0;
}
