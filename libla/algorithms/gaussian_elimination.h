#ifndef LA_GAUSSIAN_ELIMINATION_H_
#define LA_GAUSSIAN_ELIMINATION_H_

#include "libla/matrix.h"

/**
 * Performs Gaussian elimination in place on the matrix `a`, putting `a` into row-echelon form.
 * 
 * @param a The matrix in which to perform Gaussian elimination on.
 */
void GaussianElimination(Matrix *a);

/**
 * Performs Gauss-Jordan elimination in place on the matrix `a`, putting `a` into reduced row-echelon form.
 * 
 * @param a The matrix in which to perform Gauss-Jordan elimination on.
 */
void GaussJordanElimination(Matrix *a);

#endif // LA_GAUSSIAN_ELIMINATION_H_