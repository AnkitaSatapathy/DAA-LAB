#include <stdio.h>
#include <limits.h>
#define v 100
int min(int a, int b) {
    return (a < b) ? a : b;
}
int main() {
    int n; 
    int matrix[v][v]; 
    int start, target; 
    int dp[v]; 
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter the adjacency matrix (%d x %d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }
    printf("Enter starting vertex (0 to %d): ", n - 1);
    scanf("%d", &start);
    printf("Enter target vertex (0 to %d): ", n - 1);
    scanf("%d", &target);
    for (int i = 0; i < n; i++) {
        dp[i] = INT_MAX; 
    }
    dp[start] = 0; 
    for (int i = start + 1; i <= target; i++) {
        for (int j = start; j < i; j++) {
            if (matrix[j][i] != 0 && dp[j] != INT_MAX) {
                dp[i] = min(dp[i], dp[j] + matrix[j][i]);
            }
        }
    }
    if (dp[target] == INT_MAX) {
        printf("There is no path from vertex %d to vertex %d.\n", start, target);
    } else {
        printf("The minimum cost from vertex %d to vertex %d is: %d\n", start, target, dp[target]);
    }
    return 0;
}
