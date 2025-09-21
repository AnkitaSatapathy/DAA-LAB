#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#define MAX_TASKS 100
typedef struct {
    int to;
    int cost;
} Edge;
typedef struct {
    Edge edges[MAX_TASKS][MAX_TASKS];
    int edgeCount[MAX_TASKS];
} Graph;
void addEdge(Graph *graph, int from, int to, int cost) {
    graph->edges[from][graph->edgeCount[from]].to = to;
    graph->edges[from][graph->edgeCount[from]].cost = cost;
    graph->edgeCount[from]++;
}
void findMinCost(Graph *graph, int n) {
    int cost[MAX_TASKS];
    for (int i = 0; i < n; i++) {
        cost[i] = INT_MAX; 
    }
    cost[n - 1] = 0; 
    for (int i = n - 1; i >= 0; i--) {
        for (int j = 0; j < graph->edgeCount[i]; j++) {
            int nextTask = graph->edges[i][j].to;
            int taskCost = graph->edges[i][j].cost;
            if (cost[nextTask] != INT_MAX) {
                int newCost = taskCost + cost[nextTask];
                if (newCost < cost[i]) {
                    cost[i] = newCost;
                }
            }
        }
    }
    if (cost[0] == INT_MAX) {
        printf("It's not possible to complete all tasks.\n");
    } else {
        printf("The minimum total cost to complete all tasks is: %d\n", cost[0]);
    }
}
int main() {
    int n;
    Graph graph = { .edgeCount = {0} };
    printf("Enter the number of tasks: ");
    scanf("%d", &n);
    int from, to, cost;
    printf("Enter edges (from, to, cost), enter -1 -1 -1 to stop:\n");
    while (1) {
        scanf("%d %d %d", &from, &to, &cost);
        if (from == -1 && to == -1 && cost == -1) break;
        addEdge(&graph, from, to, cost);
    }
    findMinCost(&graph, n);
    return 0;
}
