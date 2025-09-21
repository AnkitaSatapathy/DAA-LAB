#include <stdio.h>
#include <limits.h>
#define MAX 16 
int tsp(int graph[MAX][MAX], int n) {
    int dp[1 << MAX][MAX];
    for (int i = 0; i < (1 << n); i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j] = INT_MAX;
        }
    }
    dp[1][0] = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        for (int u = 0; u < n; u++) {
            if (mask & (1 << u)) { 
                for (int v = 0; v < n; v++) {
                    if ((mask & (1 << v)) == 0) { 
                        int new_mask = mask | (1 << v);
                        if (dp[mask][u] + graph[u][v] < dp[new_mask][v]) {
                            dp[new_mask][v] = dp[mask][u] + graph[u][v];
                        }
                    }
                }
            }
        }
    }
    int min_cost = INT_MAX;
    for (int i = 1; i < n; i++) {
        if (dp[(1 << n) - 1][i] + graph[i][0] < min_cost) {
            min_cost = dp[(1 << n) - 1][i] + graph[i][0];
        }
    }
    return min_cost;
}
int main() {
    int n;
    int graph[MAX][MAX];
    printf("Enter the number of cities: ");
    scanf("%d", &n);
    if (n > MAX) {
        printf("Number of cities exceeds maximum allowed limit (%d).\n", MAX);
        return 1;
    }
    printf("Enter the distance matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }    
    int min_cost = tsp(graph, n);
    printf("Minimum cost of traveling salesman problem (using table method): %d\n", min_cost);
    return 0;
}
