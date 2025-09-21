#include <stdio.h>
#include <stdlib.h>
typedef struct {
    int priority;
    int value;
} PriorityItem;
typedef struct {
    PriorityItem* items;
    int size;
    int capacity;
} PriorityQueue;
void heapify(PriorityQueue* pq, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    if (left < pq->size && pq->items[left].priority < pq->items[smallest].priority)
        smallest = left;
    if (right < pq->size && pq->items[right].priority < pq->items[smallest].priority)
        smallest = right;
    if (smallest != index) {
        PriorityItem temp = pq->items[index];
        pq->items[index] = pq->items[smallest];
        pq->items[smallest] = temp;
        heapify(pq, smallest);
    }
}
void enqueue(PriorityQueue* pq, int priority, int value) {
    if (pq->size == pq->capacity) {
        pq->capacity *= 2;
        pq->items = realloc(pq->items, pq->capacity * sizeof(PriorityItem));
    }
    pq->items[pq->size].priority = priority;
    pq->items[pq->size].value = value;
    pq->size++;
    int i = pq->size - 1;
    while (i > 0 && pq->items[(i - 1) / 2].priority > pq->items[i].priority) {
        PriorityItem temp = pq->items[i];
        pq->items[i] = pq->items[(i - 1) / 2];
        pq->items[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }
}
PriorityItem dequeue(PriorityQueue* pq) {
    if (pq->size == 0) {
        printf("Error: Priority queue is empty.\n");
        exit(1);
    }
    PriorityItem root = pq->items[0];
    pq->items[0] = pq->items[pq->size - 1];
    pq->size--;
    heapify(pq, 0);
    return root;
}
int main() {
    int n, priority, value;
    PriorityQueue pq = {NULL, 0, 4};
    pq.items = (PriorityItem*)malloc(pq.capacity * sizeof(PriorityItem));
    printf("Enter the number of elements to be added to the priority queue: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter the priority and value of element %d: ", i + 1);
        scanf("%d %d", &priority, &value);
        enqueue(&pq, priority, value);
    }
    printf("Priority queue contents:\n");
    while (pq.size > 0) {
        PriorityItem item = dequeue(&pq);
        printf("Priority: %d, Value: %d\n", item.priority, item.value);
    }
    free(pq.items);
    return 0;
}