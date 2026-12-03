#ifndef LA_FULLMATRIX_H_
#define LA_FULLMATRIX_H_

#include "libla/matrix.h"

Matrix FullMatrix_New(uint64_t rows, uint64_t cols, Scalar* cells);

#endif // LA_FULLMATRIX_H_