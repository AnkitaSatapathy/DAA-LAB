#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_SIZE 500
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}
void quicksort(int arr[], int low, int high, int *comparisons, int *best_worst) {
    if (low < high) {
        int pivot_index = partition(arr, low, high);
        (*comparisons) += high - low;
        if (pivot_index == (high + low) / 2) {
            (*best_worst) = 1; 
        } else {
            (*best_worst) = 2; 
        }
        quicksort(arr, low, pivot_index - 1, comparisons, best_worst);
        quicksort(arr, pivot_index + 1, high, comparisons, best_worst);
    }
}
int main() {
    int choice, n, arr[MAX_SIZE];
    int comparisons, best_worst = 0;
    FILE *input, *output;
    while (1) {
        printf("MAIN MENU (QUICK SORT)\n");
        printf("1. Ascending Data\n");
        printf("2. Descending Data\n");
        printf("3. Random Data\n");
        printf("4. EXIT\n");
        printf("Enter option: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                input = fopen("inAsce.dat", "r");
                output = fopen("outQuickAsce.dat", "w");
                break;
            case 2:
                input = fopen("inDesc.dat", "r");
                output = fopen("outQuickDesc.dat", "w");
                break;
            case 3:
                input = fopen("inRand.dat", "r");
                output = fopen("outQuickRand.dat", "w");
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
                continue;
        }
        n = 0;
        printf("\nBefore Sorting: Content of the input file\n");
        while (fscanf(input, "%d", &arr[n]) != EOF) {
            printf("%d ", arr[n]);
            n++;
        }
        fclose(input);
        printf("\n");
        comparisons = 0;
        quicksort(arr, 0, n - 1, &comparisons, &best_worst);
        printf("\nAfter Sorting: Content of the output file\n");
        for (int i = 0; i < n; i++) {
            fprintf(output, "%d ", arr[i]);
            printf("%d ", arr[i]);
        }
        fclose(output);
        printf("\n");
        printf("Number of Comparisons: %d\n", comparisons);
        if (best_worst == 1) {
            printf("Scenario: Best-case partitioning\n");
        } else if (best_worst == 2) {
            printf("Scenario: Worst-case partitioning\n");
        }
        printf("\n");
    }
    return 0;
}