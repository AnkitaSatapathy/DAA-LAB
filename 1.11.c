#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 100
int main() {
    int n, arr[MAX_SIZE];
    FILE *file;
    file = fopen("input1.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    printf("Enter the number of elements you want to read from file: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        fscanf(file, "%d", &arr[i]);
    }
    int smallest = arr[0], second_smallest = arr[0];
    int largest = arr[0], second_largest = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < smallest) {
            second_smallest = smallest;
            smallest = arr[i];
        } else if (arr[i] < second_smallest) {
            second_smallest = arr[i];
        }
        if (arr[i] > largest) {
            second_largest = largest;
            largest = arr[i];
        } else if (arr[i] > second_largest) {
            second_largest = arr[i];
        }
    }
    printf("Second smallest element: %d\n", second_smallest);
    printf("Second largest element: %d\n", second_largest);
    fclose(file);
    return 0;
}