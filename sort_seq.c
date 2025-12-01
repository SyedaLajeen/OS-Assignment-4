#include <stdio.h>
#include <stdlib.h>

int cmp(const void *a, const void *b) {
    double x = *(double*)a;
    double y = *(double*)b;
    return (x > y) - (x < y);
}

int main() {
    int n = 200000;
    double *arr = malloc(n * sizeof(double));

    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100000;

    qsort(arr, n, sizeof(double), cmp);

    free(arr);
    return 0;
}
