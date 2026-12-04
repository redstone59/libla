#ifndef LA_FULLMATRIX_H_
#define LA_FULLMATRIX_H_

#include "libla/matrix.h"

Matrix FullMatrix_New(size_t rows, size_t cols, Scalar* cells, bool onHeap);

#endif // LA_FULLMATRIX_H_