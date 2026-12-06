CC=gcc
CFLAGS=-Wall -std=c99 -lm -I.
# is -I. necessary here?
# seems like it's only needed for `make debug` but not `make main`.

# External dependencies that require compilation
LOGGING_FILES=./logging/logging.c
EXTERNAL_DEP_FILES=${LOGGING_FILES}

# Core `libla` files
GC_FILES=./libla/gc/gc.c
ALGORITHM_FILES=./libla/algorithms/gaussian_elimination.c ./libla/algorithms/decompositions/lu.c
ARITHMETIC_FILES=./libla/arithmetic/basic.c ./libla/arithmetic/norms.c
SOLVER_FILES=./libla/algorithms/solvers/substitutions.c
MATRIX_STORAGE_FILES=./libla/matrix_storage/full_matrix.c ./libla/matrix_storage/scalar_matrix.c ./libla/matrix_storage/sparse_matrix.c
LIBLA_FILES=./libla/matrix.c ${MATRIX_STORAGE_FILES} ${ALGORITHM_FILES} ${SOLVER_FILES} ${GC_FILES} ${ARITHMETIC_FILES}

FILES=${EXTERNAL_DEP_FILES} ${LIBLA_FILES}

OBJECT_NAME=libla

init:
	@mkdir build
	@mkdir build/objects

clean:
	@rm -r ./build
	@make init

main: main.c
	@echo Building main...
	@make static
	${CC} ${CFLAGS} -o $@ $< -l:${OBJECT_NAME}.a -L./build
	@mv main ./build

# TODO: do some %.o: %.c shit to only compile the changed shit
# See:
# - https://www.twoistoomany.com/make-wildcard-patterns-aka-build-all-the-files-you-find/
# - https://stackoverflow.com/questions/4036191/sources-from-subdirectories-in-makefile
static: ${FILES}
	@echo Compiling libla to static library...
	${CC} ${CFLAGS} -c $^
	@mv *.o ./build/objects
	ar rvs ${OBJECT_NAME}.a build/objects/*
	@mv ${OBJECT_NAME}.a ./build

shared: ${FILES}
# TODO: do metaprogramming so then it also automatically creates the header file
#       better yet, turn it into a header-only library. that would be cool.
	${CC} ${CFLAGS} -shared -o ${OBJECT_NAME}.so -fPIC ${FILES}
	@mv ${OBJECT_NAME}.so ./build

debug: ${FILES}
	${CC} ${CFLAGS} -ggdb -fsanitize=address -o main main.c ${FILES} -DLA_LOG_THRESHOLD=LA_LOGLEVEL_DEBUG
	@mv main ./build

test:
	@echo TODO: test

benchmark:
	@echo TODO: benchmark