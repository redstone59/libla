#ifndef LA_NORMS_H_
#define LA_NORMS_H_

#include "libla/matrix.h"

/**
 * Returns the 1-norm of `A`.
 * 
 * @param A The matrix to get the 1-norm of.
 * 
 * @returns The 1-norm of `A`.
 */
Scalar Norm_One(Matrix A);

/**
 * Returns the 2-norm of `A`.
 * 
 * @param A The matrix to get the 2-norm of.
 * 
 * @returns The 2-norm of `A`.
 */
Scalar Norm_Two(Matrix A);

/**
 * Returns the ∞-norm of `A`.
 * 
 * @param A The matrix to get the ∞-norm of.
 * 
 * @returns The ∞-norm of `A`.
 */
Scalar Norm_Infinity(Matrix A);

/**
 * Returns the Frobenius norm of `A`.
 * 
 * @param A The matrix to get the Frobenius norm of.
 * 
 * @returns The Frobenius norm of `A`.
 */
Scalar Norm_Frobenius(Matrix A);

#endif // LA_NORMS_H_