#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_SIZE 500
void merge(int arr[], int left[], int left_size, int right[], int right_size, int *comparisons) {
    int i = 0, j = 0, k = 0;
    while (i < left_size && j < right_size) {
        if (left[i] <= right[j]) {
            arr[k++] = left[i++];
        } else {
            arr[k++] = right[j++];
        }
        (*comparisons)++;
    }
    while (i < left_size) {
        arr[k++] = left[i++];
    }
    while (j < right_size) {
        arr[k++] = right[j++];
    }
}
void merge_sort(int arr[], int size, int *comparisons) {
    if (size <= 1) {
        return;
    }
    int mid = size / 2;
    int left[mid];
    int right[size - mid];
    for (int i = 0; i < mid; i++) {
        left[i] = arr[i];
    }
    for (int i = mid; i < size; i++) {
        right[i - mid] = arr[i];
    }
    merge_sort(left, mid, comparisons);
    merge_sort(right, size - mid, comparisons);
    merge(arr, left, mid, right, size - mid, comparisons);
}
int main() {
    int option, size, comparisons;
    int arr[MAX_SIZE];
    clock_t start, end;
    double time_taken;
    while (1) {
        printf("\nMAIN MENU (MERGE SORT)\n");
        printf("1. Ascending Data\n");
        printf("2. Descending Data\n");
        printf("3. Random Data\n");
        printf("4. EXIT\n");
        printf("Enter option: ");
        scanf("%d", &option);
        switch (option) {
            case 1:
                printf("Reading data from inAsce.dat...\n");
                FILE *file_asce = fopen("inAsce.dat", "r");
                if (file_asce == NULL) {
                    printf("Error opening file inAsce.dat\n");
                    return 1;
                }
                size = 0;
                while (fscanf(file_asce, "%d", &arr[size]) == 1) {
                    size++;
                }
                fclose(file_asce);
                printf("Before Sorting: ");
                for (int i = 0; i < size; i++) {
                    printf("%d ", arr[i]);
                }
                start = clock();
                comparisons = 0;
                merge_sort(arr, size, &comparisons);
                end = clock();
                printf("\nAfter Sorting: ");
                for (int i = 0; i < size; i++) {
                    printf("%d ", arr[i]);
                }
                printf("\nNumber of Comparisons: %d", comparisons);
                time_taken = (double)(end - start) / CLOCKS_PER_SEC * 1000000000;
                printf("\nExecution Time: %f nanoseconds", time_taken);
                FILE *file_asce_out = fopen("outMergeAsce.dat", "w");
                if (file_asce_out == NULL) {
                    printf("Error opening file outMergeAsce.dat\n");
                    return 1;
                }
                for (int i = 0; i < size; i++) {
                    fprintf(file_asce_out, "%d ", arr[i]);
                }
                fclose(file_asce_out);
                printf("\nData saved to outMergeAsce.dat\n");
                break;
            case 2:
                printf("Reading data from inDesc.dat...\n");
                FILE *file_desc = fopen("inDesc.dat", "r");
                if (file_desc == NULL) {
                    printf("Error opening file inDesc.dat\n");
                    return 1;
                }
                size = 0;
                while (fscanf(file_desc, "%d", &arr[size]) == 1) {
                    size++;
                }
                fclose(file_desc);
                printf("Before Sorting: ");
                for (int i = 0; i < size; i++) {
                    printf("%d ", arr[i]);
                }
                start = clock();
                comparisons = 0;
                merge_sort(arr, size, &comparisons);
                end = clock();
                printf("\nAfter Sorting: ");
                for (int i = 0; i < size; i++) {
                    printf("%d ", arr[i]);
                }
                printf("\nNumber of Comparisons: %d", comparisons);
                time_taken = (double)(end - start) / CLOCKS_PER_SEC * 1000000000;
                printf("\nExecution Time: %f nanoseconds", time_taken);
                FILE *file_desc_out = fopen("outMergeDesc.dat", "w");
                if (file_desc_out == NULL) {
                    printf("Error opening file outMergeDesc.dat\n");
                    return 1;
                }
                for (int i = 0; i < size; i++) {
                    fprintf(file_desc_out, "%d ", arr[i]);
                }
                fclose(file_desc_out);
                printf("\nData saved to outMergeDesc.dat\n");
                break;
            case 3:
                printf("Reading data from inRand.dat...\n");
                FILE *file_rand = fopen("inRand.dat", "r");
                if (file_rand == NULL) {
                    printf("Error opening file inRand.dat\n");
                    return 1;
                }
                size = 0;
                while (fscanf(file_rand, "%d", &arr[size]) == 1) {
                    size++;
                }
                fclose(file_rand);
                printf("Before Sorting: ");
                for (int i = 0; i < size; i++) {
                    printf("%d ", arr[i]);
                }
                start = clock();
                comparisons = 0;
                merge_sort(arr, size, &comparisons);
                end = clock();
                printf("\nAfter Sorting: ");
                for (int i = 0; i < size; i++) {
                    printf("%d ", arr[i]);
                }
                printf("\nNumber of Comparisons: %d", comparisons);
                time_taken = (double)(end - start) / CLOCKS_PER_SEC * 1000000000;
                printf("\nExecution Time: %f nanoseconds", time_taken);
                FILE *file_rand_out = fopen("outMergeRand.dat", "w");
                if (file_rand_out == NULL) {
                    printf("Error opening file outMergeRand.dat\n");
                    return 1;
                }
                for (int i = 0; i < size; i++) {
                    fprintf(file_rand_out, "%d ", arr[i]);
                }
                fclose(file_rand_out);
                printf("\nData saved to outMergeRand.dat\n");
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
    return 0;
}