#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#define MAX_VERTICES 100
typedef struct Vertex {
    int key;
    int parent;
} Vertex;
typedef struct Edge {
    int source;
    int destination;
    int weight;
} Edge;
Vertex* createVertex(int key) {
    Vertex* newVertex = (Vertex*)malloc(sizeof(Vertex));
    newVertex->key = key;
    newVertex->parent = -1;
    return newVertex;
}
Edge* createEdge(int source, int destination, int weight) {
    Edge* newEdge = (Edge*)malloc(sizeof(Edge));
    newEdge->source = source;
    newEdge->destination = destination;
    newEdge->weight = weight;
    return newEdge;
}
void swap(Vertex** a, Vertex** b) {
    Vertex* temp = *a;
    *a = *b;
    *b = temp;
}
void heapify(Vertex** pQueue, int size, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && pQueue[left]->key < pQueue[smallest]->key)
        smallest = left;

    if (right < size && pQueue[right]->key < pQueue[smallest]->key)
        smallest = right;

    if (smallest != i) {
        swap(&pQueue[i], &pQueue[smallest]);
        heapify(pQueue, size, smallest);
    }
}
Vertex* extractMin(Vertex** pQueue, int* size) {
    if (*size == 0)
        return NULL;
    Vertex* root = pQueue[0];
    pQueue[0] = pQueue[*size - 1];
    (*size)--;
    heapify(pQueue, *size, 0);

    return root;
}
void decreaseKey(Vertex** pQueue, int size, Vertex* vertex, int newKey) {
    int i;
    for (i = 0; i < size; i++) {
        if (pQueue[i]->key == vertex->key) {
            pQueue[i]->key = newKey;
            break;
        }
    }
    while (i > 0 && pQueue[(i - 1) / 2]->key > pQueue[i]->key) {
        swap(&pQueue[i], &pQueue[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}
void primMST(int** adjMatrix, int numVertices, int startVertex) {
    int i, j;
    Vertex* vertices[MAX_VERTICES];
    int pQueueSize = numVertices;
    for (i = 0; i < numVertices; i++) {
        vertices[i] = createVertex(i + 1);
        vertices[i]->key = INT_MAX;
    }
    vertices[startVertex - 1]->key = 0;
    for (i = numVertices / 2 - 1; i >= 0; i--) {
        heapify(vertices, pQueueSize, i);
    }
    int totalWeight = 0;
    while (pQueueSize > 0) {
        Vertex* u = extractMin(vertices, &pQueueSize);
        if (u->parent != -1) {
            printf("%d - %d: %d\n", u->parent, u->key, adjMatrix[u->parent - 1][u->key - 1]);
            totalWeight += adjMatrix[u->parent - 1][u->key - 1];
        }
        for (i = 0; i < numVertices; i++) {
            if (adjMatrix[u->key - 1][i] != 0 && vertices[i]->key > adjMatrix[u->key - 1][i]) {
                vertices[i]->parent = u->key;
                decreaseKey(vertices, pQueueSize, vertices[i], adjMatrix[u->key - 1][i]);
            }
        }
    }
    printf("Total Weight of the Spanning Tree: %d\n", totalWeight);
}
int main() {
    int numVertices, startVertex;
    int** adjMatrix;
    printf("Enter the Number of Vertices: ");
    scanf("%d", &numVertices);
    printf("Enter the Starting Vertex: ");
    scanf("%d", &startVertex);
    adjMatrix = (int**)malloc(numVertices * sizeof(int*));
    for (int i = 0; i < numVertices; i++) {
        adjMatrix[i] = (int*)malloc(numVertices * sizeof(int));
    }
    FILE* file = fopen("inUnAdjMat.dat", "r");
    if (file == NULL) {
        printf("Error: Failed to open the input file.\n");
        return 1;
    }
    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            fscanf(file, "%d", &adjMatrix[i][j]);
        }
    }
    fclose(file);
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            printf("%d ", adjMatrix[i][j]);
        }
        printf("\n");
    }
    primMST(adjMatrix, numVertices, startVertex);
    for (int i = 0; i < numVertices; i++) {
        free(adjMatrix[i]);
    }
    free(adjMatrix);
    return 0;
}