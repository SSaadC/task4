#ifndef COMPUTE_H
#define COMPUTE_H

#include "matrix.h"

/* ThreadArg is the instruction slip passed to each thread.
   It tells the thread which rows to process and where to
   store its result. */
typedef struct {
    int          startRow;    /* first row this thread handles  */
    int          nRows;       /* how many rows to process       */
    long         partialSum;  /* thread writes result here      */
    const Matrix *matrix;     /* pointer to the shared matrix   */
} ThreadArg;

/* Launch nThreads threads to compute partial sums of matrix.
   Fills args[] with per-thread arguments before launching.
   Returns the total sum of all elements. */
long compute_parallel_sum(const Matrix *m, int nThreads,
                          ThreadArg *args);

/* The function each thread executes. */
void *compute_thread_routine(void *arg);

#endif /* COMPUTE_H */
