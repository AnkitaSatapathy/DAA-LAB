#include <stdio.h>
void heapify(int arr[], int n, int i, int is_max_heap) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (is_max_heap) {
        if (left < n && arr[left] > arr[largest])
            largest = left;
        if (right < n && arr[right] > arr[largest])
            largest = right;
    } else {
        if (left < n && arr[left] < arr[largest])
            largest = left;
        if (right < n && arr[right] < arr[largest])
            largest = right;
    }
    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest, is_max_heap);
    }
}
void heap_sort(int arr[], int n, int is_ascending) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i, is_ascending);
    for (int i = n - 1; i > 0; i--) {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, 0, is_ascending);
    }
}
int main() {
    int n;
    printf("Enter the size of the array:");
    scanf("%d",&n);
    int arr[n];
    printf("Enter array elements:");
    for(int i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
    heap_sort(arr, n, 1);
    printf("Sorted array (ascending): ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    heap_sort(arr, n, 0);
    printf("Sorted array (descending): ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    return 0;
}