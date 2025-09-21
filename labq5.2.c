#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct SYMBOL {
    char alphabet;
    int frequency;
} SYMBOL;
typedef struct NODE {
    SYMBOL symbol;
    struct NODE *left;
    struct NODE *right;
} NODE;
NODE* createNode(SYMBOL symbol, NODE* left, NODE* right) {
    NODE* newNode = (NODE*)malloc(sizeof(NODE));
    newNode->symbol = symbol;
    newNode->left = left;
    newNode->right = right;
    return newNode;
}
int compareSymbols(const void* a, const void* b) {
    return ((SYMBOL*)b)->frequency - ((SYMBOL*)a)->frequency;
}
void inOrderTraversal(NODE* root) {
    if (root) {
        inOrderTraversal(root->left);
        printf("%c ", root->symbol.alphabet);
        inOrderTraversal(root->right);
    }
}
int main() {
    int n, i;
    printf("Enter the number of distinct alphabets: ");
    scanf("%d", &n);
    SYMBOL* symbols = (SYMBOL*)malloc(n * sizeof(SYMBOL));
    printf("Enter the alphabets: ");
    for (i = 0; i < n; i++) {
        scanf(" %c", &symbols[i].alphabet);
    }
    printf("Enter its frequencies: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &symbols[i].frequency);
    }
    qsort(symbols, n, sizeof(SYMBOL), compareSymbols);
    NODE* root = NULL;
    while (n > 0) {
        NODE* left = NULL, *right = NULL;
        if (n > 1) {
            left = createNode(symbols[n - 1], NULL, NULL);
            right = createNode(symbols[n - 2], NULL, NULL);
        }
        SYMBOL newSymbol = {0, (left ? symbols[n - 1].frequency : 0) + (right ? symbols[n - 2].frequency : 0)};
        NODE* parent = createNode(newSymbol, left, right);
        n -= 2;
        root = parent;
    }
    printf("In-order traversal of the tree (Huffman): ");
    inOrderTraversal(root);
    printf("\n");
    free(symbols);
    return 0;
}






