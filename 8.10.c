#include <stdio.h>
#include <limits.h>
#define MAX 20  
int dp[1 << MAX][MAX];  
int tsp(int mask, int pos, int n, int graph[MAX][MAX]) {
    if (mask == ((1 << n) - 1)) {
        return graph[pos][0];
    }
    if (dp[mask][pos] != -1) {
        return dp[mask][pos];
    }
    int minCost = INT_MAX;
    for (int city = 0; city < n; city++) {
        if ((mask & (1 << city)) == 0) { 
            int newCost = graph[pos][city] + tsp(mask | (1 << city), city, n, graph);
            if (newCost < minCost) {
                minCost = newCost;
            }
        }
    }
    return dp[mask][pos] = minCost;
}
int tsp_dp_memoization(int n, int graph[MAX][MAX]) {
    for (int i = 0; i < (1 << n); i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j] = -1;
        }
    }
    return tsp(1, 0, n, graph);
}
int main() {
    int n;
    printf("Enter the number of cities: ");
    scanf("%d", &n);
    int graph[MAX][MAX];
    printf("Enter the distance matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }
    int min_cost = tsp_dp_memoization(n, graph);
    printf("Minimum cost of traveling salesman problem (using memoization): %d\n", min_cost);
    return 0;
}
