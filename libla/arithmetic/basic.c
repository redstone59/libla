#include "basic.h"

#include "libla/common.h"
#include "libla/gc/gc.h"
#include "libla/matrix_storage/scalar_matrix.h"

#include "libla/algorithms/algorithms.h"
#include "libla/algorithms/decompositions/lu.h"

Matrix Matrix_Add(Matrix a, Matrix b) {
    assert(a.rows == b.rows && a.cols == b.cols);

    Matrix_Mark(&a);
    Matrix_Mark(&b);

    int size = a.rows * a.cols;
    Scalar *elements = GC_Alloc(size * sizeof(Scalar));
    for (int i = 0; i < size; i++) {
        elements[i] = Matrix_GetAtIndex(&a, i) + Matrix_GetAtIndex(&b, i);
    }

    Matrix sum = Matrix_New(a.rows, a.cols, elements);
    Matrix_Mark(&sum);
    return sum;
}

Matrix Matrix_Sub(Matrix a, Matrix b) {
    return Matrix_Add(a, Matrix_MultiplyScalar(b, -1));
}

static Scalar _Matrix_GetProductCell(Matrix a, Matrix b, int row, int col) {
    int n = a.cols;
    Scalar out = 0;

    for (int i = 0; i < n; i++) {
        out += Matrix_GetCell(&a, row, i) * Matrix_GetCell(&b, i, col);
    }

    return out;
}

Matrix Matrix_Multiply(Matrix a, Matrix b) {
    assert(a.cols == b.rows);

    Matrix_Mark(&a);
    Matrix_Mark(&b);

    size_t numElements = a.rows * b.cols;
    Scalar *elements = GC_Alloc(numElements * sizeof(Scalar));

    // "schoolyard" method of multiplying matrices (O(n^3))
    for (int row = 0; row < a.rows; row++) {
        for (int col = 0; col < b.cols; col++) {
            int index = row * b.cols + col;
            elements[index] = _Matrix_GetProductCell(a, b, row, col);
        }
    }

    Matrix product = Matrix_New(a.rows, b.cols, elements);
    Matrix_Mark(&product);
    return product;
}

Matrix Matrix_AddScalar(Matrix a, Scalar scalar) {
    return Matrix_Add(a, ScalarMatrix_New(a.rows, a.cols, &scalar, false));
}

Matrix Matrix_SubScalar(Matrix a, Scalar scalar) {
    return Matrix_AddScalar(a, -1 * scalar);
}

Matrix Matrix_MultiplyScalar(Matrix a, Scalar scalar) {
    size_t numElements = a.rows * a.cols;
    Scalar* elements = GC_Alloc(numElements * sizeof(Scalar));
    
    // Only loop non-zero elements (if sparse storage)
    for (int i = 0; i < numElements; i++) {
        elements[i] = Matrix_GetAtIndex(&a, i) * scalar;
    }

    // TODO: Return same type of matrix back instead of full storage matrix.
    return Matrix_New(a.rows, a.cols, elements);
}

Matrix Matrix_Inverse(Matrix self) {
    panic_if(self.rows != self.cols, "Attempted to get the inverse of a non-square matrix!");

    // TODO: check determinant = 0

    Matrix eye = Matrix_Identity(self.rows);
    Matrix augmented = Matrix_Augment(self, eye);
    GaussJordanElimination(&augmented);
    Matrix inverse = Matrix_GetRange(
        &augmented, 
        RANGE_EXCLUSIVE(0, self.rows),
        RANGE_EXCLUSIVE(self.cols, self.cols * 2)
    );

    Matrix_Destroy(&eye);
    Matrix_Destroy(&augmented);

    return inverse;
}

Scalar Matrix_Det(Matrix self) {
    panic_if(self.rows != self.cols, "Attempted to get the determinant of a non-square matrix!");
    // TODO: use simpler methods on 2x2 and 3x3 matrices

    // NOTE: for large matrices use LU decomposition
    //      A = LU
    // det(A) = det(LU)
    // det(A) = det(L)det(U)
    //
    // Since L and U are triangular, determinant is product of diagonal entries.
    Matrix L, U;
    Decompose_LU(self, &L, &U);

    Scalar det = 1;
    for (size_t i = 0; i < self.rows; i++) {
        det *= Matrix_GetCell(&L, i, i) * Matrix_GetCell(&U, i, i);
        if (det == 0) break;
    }

    Matrix_Destroy(&L);
    Matrix_Destroy(&U);

    return det;
}

Matrix Matrix_Transpose(Matrix a) {
    size_t numElements = a.rows * a.cols;
    Scalar* elements = GC_Alloc(numElements * sizeof(Scalar));
    Matrix transposed = Matrix_New(a.cols, a.rows, elements);

    for (size_t row = 0; row < a.rows; row++) {
        for (size_t col = 0; col < a.cols; col++) {
            Matrix_SetCell(
                &transposed, 
                col, row, 
                Matrix_GetCell(&a, row, col)
            );
        }
    }

    Matrix_Mark(&transposed);
    return transposed;
}