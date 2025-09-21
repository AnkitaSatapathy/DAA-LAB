#include <stdio.h>
void EXCHANGE(int *p, int *q) {
    int temp = *p;
    *p = *q;
    *q = temp;
}
void ROTATE_RIGHT(int *p1, int p2) {
    if (p2 > 1) {
        int last = p1[p2 - 1];
        for (int i = p2 - 1; i > 0; i--) {
            EXCHANGE(&p1[i], &p1[i - 1]);
        }
        p1[0] = last;
    }
}
int main() {
    int N;
    printf("Enter the size of the array N: ");
    scanf("%d", &N);
    int A[N];
    printf("Enter an array A of size %d: ", N);
    for (int i = 0; i < N; i++) {
        scanf("%d", &A[i]);
    }
    int p2;
    printf("Enter the number of elements to rotate: ");
    scanf("%d", &p2);
    ROTATE_RIGHT(A, p2);
    printf("Array after rotating the first %d elements to the right by one position:\n", p2);
    for (int i = 0; i < N; i++) {
        printf("%d ", A[i]);
    }
    printf("\n");
    return 0;
}