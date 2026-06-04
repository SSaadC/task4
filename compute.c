#include "compute.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *compute_thread_routine(void *arg) {
    int i, j;
    ThreadArg *curr = (ThreadArg *) arg;
    long sum = 0;

    for (i = 0; i < curr->nRows; i++)
        for (j = 0; j < curr->matrix->cols; j++)
            sum += matrix_get(curr->matrix,
                              curr->startRow + i, j);

    curr->partialSum = sum;
    return NULL;
}

long compute_parallel_sum(const Matrix *m, int nThreads,
                          ThreadArg *args) {
    pthread_t threads[256];
    int i;
    long totalSum = 0;

    /* Calculate how many rows each thread gets */
    int rowsPerThread = m->rows / nThreads;
    int remainder     = m->rows % nThreads;

    /* Fill instruction slips for each thread */
    for (i = 0; i < nThreads; i++) {
        args[i].startRow  = i * rowsPerThread;
        args[i].matrix    = m;

        /* Last thread takes any leftover rows */
        if (i == nThreads - 1)
            args[i].nRows = rowsPerThread + remainder;
        else
            args[i].nRows = rowsPerThread;
    }

    /* Launch all threads */
    for (i = 0; i < nThreads; i++)
        pthread_create(&threads[i], NULL,
                       compute_thread_routine, &args[i]);

    /* Wait for all threads and collect results */
    for (i = 0; i < nThreads; i++) {
        pthread_join(threads[i], NULL);
        printf("  Thread %d done → partial sum: %ld\n",
               i, args[i].partialSum);
        totalSum += args[i].partialSum;
    }

    return totalSum;
}
