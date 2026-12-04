#ifndef LA_ARITHMETIC_H_
#define LA_ARITHMETIC_H_

#include "libla/matrix.h"

Matrix Matrix_Add(Matrix a, Matrix b);
Matrix Matrix_Sub(Matrix a, Matrix b);
Matrix Matrix_Multiply(Matrix a, Matrix b);

Matrix Matrix_AddScalar(Matrix a, Scalar scalar);
Matrix Matrix_SubScalar(Matrix a, Scalar scalar);
Matrix Matrix_MultiplyScalar(Matrix a, Scalar scalar);

Matrix Matrix_Inverse(Matrix self);
Scalar Matrix_Det(Matrix self);
Matrix Matrix_Transpose(Matrix self);

#endif // LA_ARITHMETIC_H_