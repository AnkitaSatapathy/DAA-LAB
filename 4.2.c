#include <stdio.h>
#include <stdlib.h>
typedef struct {
    int value;
    int weight;
} Item;
int compare(const void* a, const void* b) {
    Item* item1 = (Item*)a;
    Item* item2 = (Item*)b;
    double ratio1 = (double)item1->value / item1->weight;
    double ratio2 = (double)item2->value / item2->weight;
    if (ratio1 < ratio2)
        return 1;
    else if (ratio1 > ratio2)
        return -1;
    else
        return 0;
}
double fractional_knapsack(Item* items, int n, int capacity, int max_items) {
    double total_value = 0;
    int items_taken = 0;
    qsort(items, n, sizeof(Item), compare);
    for (int i = 0; i < n && items_taken < max_items && capacity > 0; i++) {
        if (items[i].weight <= capacity) {
            total_value += items[i].value;
            capacity -= items[i].weight;
            items_taken++;
        }
    }
    return total_value;
}
int main() {
    int n, capacity, max_items;
    printf("Enter the number of items: ");
    scanf("%d", &n);
    Item* items = (Item*)malloc(n * sizeof(Item));
    for (int i = 0; i < n; i++) {
        printf("Item %d:\n", i + 1);
        printf("Value and Weight: ");
        scanf("%d %d", &items[i].value,&items[i].weight);
    }
    printf("Enter the knapsack capacity: ");
    scanf("%d", &capacity);
    printf("Enter the maximum number of items that can be taken: ");
    scanf("%d", &max_items);
    printf("With the constraint that items cannot be split the total value is:\n");
    double total_value = fractional_knapsack(items, n, capacity, max_items);
    printf("Total value: %.2f\n", total_value);
    free(items);
    return 0;
}