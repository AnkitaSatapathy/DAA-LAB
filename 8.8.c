#include <stdio.h>
#include <limits.h>
#define MAX_KEYS 100
#define INF INT_MAX
int construct_obst(int keys[], int freq[], int n) {
    int cost[MAX_KEYS][MAX_KEYS] = {0};
    for (int i = 0; i < n; i++) {
        cost[i][i] = freq[i]; 
    }
    for (int length = 2; length <= n; length++) {
        for (int i = 0; i <= n - length; i++) {
            int j = i + length - 1;
            cost[i][j] = INF;
            int totalFreq = 0;
            for (int k = i; k <= j; k++) {
                totalFreq += freq[k];
            }
            for (int r = i; r <= j; r++) {
                int c = (r > i ? cost[i][r - 1] : 0) +
                        (r < j ? cost[r + 1][j] : 0) +
                        totalFreq;
                if (c < cost[i][j]) {
                    cost[i][j] = c;
                }
            }
        }
    }
    return cost[0][n - 1];
}
int main() {
    int keys[MAX_KEYS];
    int freq[MAX_KEYS];
    int n;
    printf("Enter the number of keys: ");
    scanf("%d", &n);
    printf("Enter keys and their corresponding frequencies:\n");
    for (int i = 0; i < n; i++) {
        printf("Key %d: ", i + 1);
        scanf("%d", &keys[i]);
        printf("Frequency %d: ", i + 1);
        scanf("%d", &freq[i]);
    }
    int min_cost = construct_obst(keys, freq, n);
    printf("Minimum cost of constructing OBST: %d\n", min_cost);
    return 0;
}
