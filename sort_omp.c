#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int cmp(const void *a, const void *b) {
    double x = *(double*)a;
    double y = *(double*)b;
    return (x > y) - (x < y);
}

int main() {
    int n = 200000;
    double *arr = malloc(sizeof(double)*n);

    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100000;

    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        int threads = omp_get_num_threads();
        int chunk = n / threads;

        int start = id * chunk;
        int end = (id == threads - 1) ? n : (id + 1) * chunk;

        qsort(arr + start, end - start, sizeof(double), cmp);
    }

    qsort(arr, n, sizeof(double), cmp);

    free(arr);
    return 0;
}
