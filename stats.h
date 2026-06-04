#ifndef STATS_H
#define STATS_H

#include "matrix.h"

/* Stats holds all computed statistics for the matrix. */
typedef struct {
    long   total;      /* sum of all elements              */
    double mean;       /* average value                    */
    double variance;   /* average squared deviation        */
    double stddev;     /* square root of variance          */
    long   minVal;     /* minimum temperature              */
    long   maxVal;     /* maximum temperature              */
} Stats;

/* Compute all statistics from the matrix.
   Returns a filled Stats struct. */
Stats stats_compute(const Matrix *m, long totalSum);

#endif /* STATS_H */
