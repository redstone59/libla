#ifndef LA_LU_H_
#define LA_LU_H_

#include "libla/matrix.h"

/**
 * Sets the values of `l` and `u` such that `Matrix_Multiply(l, u)` is equal to `a`.
 * 
 * @param a The matrix to decompose
 * @param l The lower triangular half of the decomposition
 * @param u The upper triangular half of the decomposition
 */
void Decompose_LU(Matrix a, Matrix *l, Matrix *u);

#endif // LA_LU_H_