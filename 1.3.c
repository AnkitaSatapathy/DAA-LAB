#include <stdio.h>
#define MAX_SIZE 100
int findDuplicateCount(int arr[], int n) {
    int duplicateCount = 0;
    int visited[MAX_SIZE] = {0};   
    for (int i = 0; i < n; i++) {
        if (visited[i] != -1) {
            int count = 1;
            for (int j = i + 1; j < n; j++) {
                if (arr[i] == arr[j]) {
                    visited[j] = -1;
                    count++;
                }
            }
            if (count > 1) {
                duplicateCount++;
            }
        }
    }  
    return duplicateCount;
}
int findMostRepeatingElement(int arr[], int n) {
    int maxCount = 0;
    int mostRepeatedElement = arr[0];   
    for (int i = 0; i < n; i++) {
        int count = 1;
        for (int j = i + 1; j < n; j++) {
            if (arr[i] == arr[j]) {
                count++;
            }
        }
        if (count > maxCount) {
            maxCount = count;
            mostRepeatedElement = arr[i];
        }
    }   
    return mostRepeatedElement;
}
int main() {
    FILE *fp;
    int n;
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("File not found or unable to open.\n");
        return 1;
    }   
    printf("Enter how many numbers you want to read from file: ");
    scanf("%d", &n);    
    int arr[MAX_SIZE];
    for (int i = 0; i < n; i++) {
        fscanf(fp, "%d", &arr[i]);
    }    
    fclose(fp);
    printf("The content of the array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    int duplicateCount = findDuplicateCount(arr, n);
    printf("Total number of duplicate values = %d\n", duplicateCount);
    int mostRepeatedElement = findMostRepeatingElement(arr, n);
    printf("The most repeating element in the array = %d\n", mostRepeatedElement);   
    return 0;
}
