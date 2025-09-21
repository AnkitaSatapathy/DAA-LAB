#include <stdio.h>
#include <stdlib.h>
typedef struct {
    int item_id;
    float item_profit;
    float item_weight;
    float profit_weight_ratio;
} ITEM;
void heapify(ITEM *items, int n, int i);
void heapsort(ITEM *items, int n);
void heapsort(ITEM *items, int n) {
    int i, j;
    ITEM temp;
    for (i = n / 2 - 1; i >= 0; i--)
        heapify(items, n, i);
    for (i = n - 1; i > 0; i--) {
        temp = items[0];
        items[0] = items[i];
        items[i] = temp;
        heapify(items, i, 0);
    }
}
void heapify(ITEM *items, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n && items[left].profit_weight_ratio > items[largest].profit_weight_ratio)
        largest = left;
    if (right < n && items[right].profit_weight_ratio > items[largest].profit_weight_ratio)
        largest = right;
    if (largest != i) {
        ITEM temp = items[i];
        items[i] = items[largest];
        items[largest] = temp;
        heapify(items, n, largest);
    }
}
int main() {
    int n, i;
    float knapsack_capacity;
    float total_profit = 0.0;
    printf("Enter the number of items: ");
    scanf("%d", &n);
    ITEM *items = (ITEM *)malloc(n * sizeof(ITEM));
    for (i = 0; i < n; i++) {
        printf("Enter the profit and weight of item no %d: ", i + 1);
        scanf("%f %f", &items[i].item_profit, &items[i].item_weight);
        items[i].item_id = i + 1;
        items[i].profit_weight_ratio = items[i].item_profit / items[i].item_weight;
    }
    printf("Enter the capacity of knapsack: ");
    scanf("%f", &knapsack_capacity);
    heapsort(items, n);
    printf("\nItem No\tprofit\tWeight\tAmount to be taken\n");
    for (i = 0; i < n; i++) {
        if (knapsack_capacity >= items[i].item_weight) {
            printf("%d\t%.6f\t%.6f\t1.000000\n", items[i].item_id, items[i].item_profit, items[i].item_weight);
            total_profit += items[i].item_profit;
            knapsack_capacity -= items[i].item_weight;
        } else {
            printf("%d\t%.6f\t%.6f\t%.6f\n", items[i].item_id, items[i].item_profit, items[i].item_weight, knapsack_capacity / items[i].item_weight);
            total_profit += items[i].item_profit * (knapsack_capacity / items[i].item_weight);
            knapsack_capacity = 0;
            break;
        }
    }
    printf("Maximum profit: %.6f\n", total_profit);
    free(items);
    return 0;
}