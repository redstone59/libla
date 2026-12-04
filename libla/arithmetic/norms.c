#include "norms.h"

#include <string.h>
#include <tgmath.h>
#include "libla/common.h"

Scalar Norm_One(Matrix A) {
    Scalar columnSums[A.cols];
    memset(columnSums, 0, A.cols * sizeof(Scalar));
    
    for (size_t col = 0; col < A.cols; col++) {
        for (size_t row = 0; row < A.rows; row++) {
            Scalar cell = Matrix_GetCell(&A, row, col);
            columnSums[col] += LA_ABS(cell);
        }
    }

    Scalar norm = columnSums[0];
    for (size_t i = 0; i < A.cols; i++) {
        if (columnSums[i] > norm) {
            norm = columnSums[i];
        }
    }
    return norm;
}

Scalar Norm_Two(Matrix A) {
    not_implemented;
}

Scalar Norm_Infinity(Matrix A) {
    Scalar rowSums[A.rows];
    memset(rowSums, 0, A.rows * sizeof(Scalar));
    
    for (size_t row = 0; row < A.rows; row++) {
        for (size_t col = 0; col < A.cols; col++) {
            Scalar cell = Matrix_GetCell(&A, row, col);
            rowSums[row] += LA_ABS(cell); 
        }
    }

    Scalar norm = rowSums[0];
    for (size_t i = 0; i < A.cols; i++) {
        if (rowSums[i] > norm) {
            norm = rowSums[i];
        }
    }
    return norm;
}

Scalar Norm_Frobenius(Matrix A) {
    Scalar norm = 0;
    for (size_t i = 0; i < A.count; i++) {
        Scalar cell = Matrix_GetAtIndex(&A, i);
        norm += cell * cell;
    }

    return sqrt(norm);
}