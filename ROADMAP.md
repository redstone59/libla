# Roadmap for `libla`

*Last updated: 7/12/26*

- **Data**
    - [ ] More comprehensive matrix storage
        - [x] Full storage matrices
        - [x] Sparse
        - [ ] Compressed Sparse Row (CSR)
        - [ ] Triangular/Symmetric
        - [ ] Banded matrices
        - [ ] Be able to convert between any of these matrix types
    - [x] Be able to use types other than `float`s in matrices
        - [ ] Non-primitive types allowed with type generic math macros

- **Memory**
    - [x] Ability to decouple from `libc` memory functions
    - [x] Use of arenas or a garbage collector to prevent leaks
        - [x] Potentially change garbage collector to hashmap/fat pointer for speed (if it is actually faster)
        - [ ] Change `rgc` to generational garbage collector?

- **Matrix operations**
    - [x] Basic matrix-matrix arithmetic
    - [x] Basic matrix-scalar arithmetic
    - [x] Determinants and inverses
    - [x] Elementary row operations
    - [ ] Check matrix properties
        - [ ] Cache matrix properties for speed
    - [x] Get/Set row/column of matrix
        - [x] Get/Set arbitrary range of cells
    - [ ] Norms
        - [x] 1-norm (maximum absolute column sum)
        - [ ] 2-norm (largest singular value)
        - [x] infinity-norm (maximum absolute row sum)
        - [x] Frobenius norm
    - [x] Matrix augmentation

- **Algorithms**
    - [x] Gaussian Elimination
    - [x] Gauss-Jordan Elimination
    - [x] Forward substitution
    - [x] Backward substitution
    - [ ] Matrix decompositions
        - [x] LU decomposition
        - [ ] LDL^T decomposition
        - [ ] QR decomposition
        - [ ] Cholesky decomposition GG^T
        - [ ] Eigendecomposition VDV^-1
        - [ ] Singular value decomposition
    - [ ] Generalised matrix linear equation solver (a la MATLAB's `x = A \ b`)

- **Other**
    - [ ] Figure/image generation
    - [ ] Testing codebase with `make test`
        - [ ] Benchmark system
    - [ ] Some way to test if this shit is good on other platforms
    - [ ] Build into stb-style single-header library(?)
    - [x] Logging system (i.e. warn floating point error, etc.)
        - [x] Write log to other file streams other than `stderr`
        - [x] Pull outside of `libla` directory
    - [x] Make `DynamicArray` type generic
    - [ ] Modularity
        - [x] Pull `logging` outside of `libla`
        - [x] Pull `array` outside of `libla`
        - [x] Pull `gc` outside of `libla`
    - [ ] Allow ranges to be backwards
    - [ ] Allow ranges to have arbitrary step size
    - [ ] Some way to make a "scratch space" scope where all allocations happen on an arena so it can be freed at once.