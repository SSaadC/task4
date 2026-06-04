#ifndef MATRIX_H
#define MATRIX_H

/* The Matrix struct wraps the raw pointer with its dimensions.
   This way any function receiving a Matrix* knows its own size
   without needing separate rows/cols parameters. */

typedef struct {
    long *data;   /* flat 1D array storing all values     */
    int   rows;   /* number of rows                       */
    int   cols;   /* number of columns                    */
} Matrix;

/* Allocate a new matrix of given dimensions.
   Returns NULL if allocation fails. */
Matrix *matrix_create(int rows, int cols);

/* Fill matrix with simulated temperature values. */
void    matrix_fill(Matrix *m);

/* Print matrix to stdout (only use for small matrices). */
void    matrix_print(const Matrix *m);

/* Free all memory used by the matrix. */
void    matrix_free(Matrix *m);

/* Safe element access — returns value at (row, col). */
long    matrix_get(const Matrix *m, int row, int col);

#endif /* MATRIX_H */
