#include "stats.h"
#include <math.h>
#include <float.h>

Stats stats_compute(const Matrix *m, long totalSum) {
    Stats s;
    int i;
    int n = m->rows * m->cols;

    /* Total and mean */
    s.total = totalSum;
    s.mean  = (double)totalSum / n;

    /* Variance, min, max — one pass through the data */
    double sumSq = 0.0;
    s.minVal = m->data[0];
    s.maxVal = m->data[0];

    for (i = 0; i < n; i++) {
        double diff = (double)m->data[i] - s.mean;
        sumSq += diff * diff;

        if (m->data[i] < s.minVal) s.minVal = m->data[i];
        if (m->data[i] > s.maxVal) s.maxVal = m->data[i];
    }

    s.variance = sumSq / n;
    s.stddev   = sqrt(s.variance);

    return s;
}
