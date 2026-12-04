#ifndef LA_SCALARMATRIX_H_
#define LA_SCALARMATRIX_H_

#include "libla/matrix.h"

// This matrix type is only used in one case - matrix-scalar addition. This is not recommended to be used by the end-user.
Matrix ScalarMatrix_New(size_t rows, size_t cols, Scalar *value, bool onHeap);

#endif // LA_SCALARMATRIX_H_