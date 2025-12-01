#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define THREADS 4
int n = 200000;
double *arr;

int cmp(const void *a, const void *b) {
    double x = *(double*)a;
    double y = *(double*)b;
    return (x > y) - (x < y);
}

typedef struct {
    int start;
    int end;
} Range;

void* sort_part(void* arg) {
    Range *r = (Range*)arg;
    qsort(arr + r->start, r->end - r->start, sizeof(double), cmp);
    return NULL;
}

int main() {
    arr = malloc(sizeof(double)*n);

    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100000;

    pthread_t tid[THREADS];
    Range ranges[THREADS];

    int chunk = n / THREADS;

    for (int i = 0; i < THREADS; i++) {
        ranges[i].start = i * chunk;
        ranges[i].end = (i == THREADS - 1) ? n : (i + 1) * chunk;
        pthread_create(&tid[i], NULL, sort_part, &ranges[i]);
    }

    for (int i = 0; i < THREADS; i++)
        pthread_join(tid[i], NULL);

    // final merge sort
    qsort(arr, n, sizeof(double), cmp);

    free(arr);
    return 0;
}
