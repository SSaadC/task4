#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>

Matrix *matrix_create(int rows, int cols) {
    /* Allocate the struct itself */
    Matrix *m = malloc(sizeof(Matrix));
    if (!m) {
        perror("malloc Matrix struct");
        return NULL;
    }

    /* Allocate the flat data array */
    m->data = malloc(rows * cols * sizeof(long));
    if (!m->data) {
        perror("malloc Matrix data");
        free(m);
        return NULL;
    }

    m->rows = rows;
    m->cols = cols;
    return m;
}

void matrix_fill(Matrix *m) {
    /* Simulate temperature sensor readings.
       In a real system, this would read from actual sensors. */
    int i, j;
    for (i = 0; i < m->rows; i++)
        for (j = 0; j < m->cols; j++)
            m->data[i * m->cols + j] = i + m->cols * j;
}

long matrix_get(const Matrix *m, int row, int col) {
    return m->data[row * m->cols + col];
}

void matrix_print(const Matrix *m) {
    int i, j;
    printf("Matrix [%d x %d]:\n", m->rows, m->cols);
    for (i = 0; i < m->rows; i++) {
        printf("  [");
        for (j = 0; j < m->cols; j++)
            printf("%ld ", matrix_get(m, i, j));
        printf("]\n");
    }
}

void matrix_free(Matrix *m) {
    if (!m) return;
    free(m->data);   /* free the data first */
    free(m);         /* then free the struct */
}
