#ifndef MATRIX_H
#define MATRIX_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct {
    uint32_t rows;
    uint32_t columns;
    char *values;
} matrix_t;

matrix_t matrix_create(uint32_t rows, uint32_t columns);
matrix_t matrix_create_initialized(uint32_t rows, uint32_t columns, char value);
matrix_t matrix_create_from_initializer(uint32_t rows, uint32_t columns, char (*initializer)(uint32_t row, uint32_t column));

char matrix_at(const matrix_t *matrix, uint32_t row, uint32_t column);
void matrix_set_value(matrix_t *matrix, uint32_t row, uint32_t column, char value);
void matrix_fill(matrix_t *matrix, char value);

bool matrix_equal(const matrix_t *left, const matrix_t *right);
void matrix_print(const matrix_t *matrix);

matrix_t matrix_copy(const matrix_t *matrix);
matrix_t matrix_move(matrix_t *source);

matrix_t matrix_transposed(const matrix_t *matrix);
void matrix_transpose(matrix_t *matrix);

matrix_t matrix_reversed_row(const matrix_t *matrix, uint32_t row);
void matrix_reverse_row(matrix_t *matrix, uint32_t row);

matrix_t matrix_reversed_rows(const matrix_t *matrix);
void matrix_reverse_rows(matrix_t *matrix);

matrix_t matrix_reversed_column(const matrix_t *matrix, uint32_t column);
void matrix_reverse_column(matrix_t *matrix, uint32_t column);

matrix_t matrix_reversed_columns(const matrix_t *matrix);
void matrix_reverse_columns(matrix_t *matrix);

matrix_t matrix_rotated(const matrix_t *matrix);
void matrix_rotate(matrix_t *matrix);

void matrix_destroy(matrix_t *matrix);

#endif  // MATRIX_H

#ifdef MATRIX_H_IMPLEMENTATION

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define matrix_value(matrix, row, column) (matrix).values[(row) * (matrix).columns + (column)]

matrix_t matrix_create(uint32_t rows, uint32_t columns) {
    assert(rows > 0);
    assert(columns > 0);

    char *values = (char *)malloc(sizeof(char) * rows * columns);
    if (!values) {
        fprintf(stderr, "matrix_t error: malloc() failed to allocate memory\n");
        exit(EXIT_FAILURE);
    }
    return (matrix_t){
        .columns = columns,
        .rows = rows,
        .values = values,
    };
}

matrix_t matrix_create_initialized(uint32_t rows, uint32_t columns, char value) {
    matrix_t matrix = matrix_create(rows, columns);
    for (uint32_t row = 0; row < rows; row++) {
        for (uint32_t column = 0; column < columns; column++) {
            matrix_value(matrix, row, column) = value;
        }
    }
    return matrix;
}

matrix_t matrix_create_from_initializer(uint32_t rows, uint32_t columns, char (*initializer)(uint32_t row, uint32_t column)) {
    assert(initializer);

    matrix_t matrix = matrix_create(rows, columns);
    for (uint32_t row = 0; row < rows; row++) {
        for (uint32_t column = 0; column < columns; column++) {
            matrix_value(matrix, row, column) = initializer(row, column);
        }
    }
    return matrix;
}

char matrix_at(const matrix_t *matrix, uint32_t row, uint32_t column) {
    assert(matrix);
    assert(row < matrix->rows);
    assert(column < matrix->columns);

    return matrix_value(*matrix, row, column);
}

void matrix_set_value(matrix_t *matrix, uint32_t row, uint32_t column, char value) {
    assert(matrix);
    assert(row < matrix->rows);
    assert(column < matrix->columns);

    matrix_value(*matrix, row, column) = value;
}

void matrix_fill(matrix_t *matrix, char value) {
    assert(matrix);

    for (uint32_t i = 0; i < matrix->rows; i++) {
        for (uint32_t j = 0; j < matrix->columns; j++) {
            matrix_value(*matrix, i, j) = value;
        }
    }
}

bool matrix_equal(const matrix_t *left, const matrix_t *right) {
    if (!left && !right) {
        return true;
    }
    if (!left || !right) {
        return false;
    }
    if (left->columns != right->columns || left->rows != right->rows) {
        return false;
    }
    if (!left->values && !right->values) {
        return true;
    }
    if (!left->values || !right->values) {
        return false;
    }

    for (uint32_t i = 0; i < left->rows; i++) {
        for (uint32_t j = 0; j < left->columns; j++) {
            if (matrix_value(*left, i, j) != matrix_value(*right, i, j)) {
                return false;
            }
        }
    }
    return true;
}

void matrix_print(const matrix_t *matrix) {
    if (!matrix) {
        printf("NULL\n");
        return;
    }
    if (matrix->columns == 0 || matrix->rows == 0) {
        printf("[]\n");
        return;
    }

    printf("[");
    for (uint32_t row = 0; row < matrix->rows - 1; row++) {
        for (uint32_t column = 0; column < matrix->columns - 1; column++) {
            printf("%c, ", matrix_value(*matrix, row, column));
        }
        printf("%c\n ", matrix_value(*matrix, row, matrix->columns - 1));
    }
    for (uint32_t column = 0; column < matrix->columns - 1; column++) {
        printf("%c, ", matrix_value(*matrix, matrix->rows - 1, column));
    }
    printf("%c]\n", matrix_value(*matrix, matrix->rows - 1, matrix->columns - 1));
}

matrix_t matrix_copy(const matrix_t *matrix) {
    if (!matrix) {
        fprintf(stderr, "matrix_t warning: attempted to copy a NULL matrix, returned an empty matrix instead\n");
        return matrix_create(0, 0);
    }

    matrix_t copy = matrix_create(matrix->rows, matrix->columns);
    memcpy(copy.values, matrix->values, sizeof(double) * matrix->rows * matrix->columns);
    return copy;
}

matrix_t matrix_move(matrix_t *source) {
    if (!source) {
        fprintf(stderr, "matrix_t warning: attempted to move a NULL matrix, returned an empty matrix instead\n");
        return matrix_create(0, 0);
    }

    matrix_t destination;
    destination.columns = source->columns;
    destination.rows = source->rows;
    destination.values = source->values;

    source->columns = 0;
    source->rows = 0;
    source->values = NULL;

    return destination;
}

matrix_t matrix_transposed(const matrix_t *matrix) {
    assert(matrix);

    matrix_t transposed = matrix_create(matrix->columns, matrix->rows);
    for (uint32_t row = 0; row < matrix->rows; row++) {
        for (uint32_t column = 0; column < matrix->columns; column++) {
            matrix_value(transposed, column, row) = matrix_value(*matrix, row, column);
        }
    }
    return transposed;
}

void matrix_transpose(matrix_t *matrix) {
    assert(matrix);

    if (matrix->rows == matrix->columns) {
        double tmp;
        for (uint32_t row = 0; row < matrix->rows; row++) {
            for (uint32_t column = 0; (column < matrix->columns) && (column <= row); column++) {
                tmp = matrix_value(*matrix, row, column);
                matrix_value(*matrix, row, column) = matrix_value(*matrix, column, row);
                matrix_value(*matrix, column, row) = tmp;
            }
        }
    } else {
        matrix_t transposed = matrix_create(matrix->columns, matrix->rows);
        for (uint32_t row = 0; row < matrix->rows; row++) {
            for (uint32_t column = 0; column < matrix->columns; column++) {
                matrix_value(transposed, column, row) = matrix_value(*matrix, row, column);
            }
        }
        matrix_destroy(matrix);
        *matrix = transposed;
    }
}

matrix_t matrix_reversed_row(const matrix_t *matrix, uint32_t row) {
    assert(matrix);
    assert(row < matrix->rows);

    matrix_t reversed = matrix_copy(matrix);
    matrix_reverse_row(&reversed, row);
    return reversed;
}

void matrix_reverse_row(matrix_t *matrix, uint32_t row) {
    assert(matrix);
    assert(row < matrix->rows);

    double tmp;
    for (uint32_t column = 0; column < matrix->columns / 2; column++) {
        tmp = matrix_value(*matrix, row, column);
        matrix_value(*matrix, row, column) = matrix_value(*matrix, row, matrix->columns - column - 1);
        matrix_value(*matrix, row, matrix->columns - column - 1) = tmp;
    }
}

matrix_t matrix_reversed_rows(const matrix_t *matrix) {
    assert(matrix);

    matrix_t reversed = matrix_copy(matrix);
    matrix_reverse_rows(&reversed);
    return reversed;
}

void matrix_reverse_rows(matrix_t *matrix) {
    assert(matrix);

    double tmp;
    for (uint32_t row = 0; row < matrix->rows; row++) {
        for (uint32_t column = 0; column < matrix->columns / 2; column++) {
            tmp = matrix_value(*matrix, row, column);
            matrix_value(*matrix, row, column) = matrix_value(*matrix, row, matrix->columns - column - 1);
            matrix_value(*matrix, row, matrix->columns - column - 1) = tmp;
        }
    }
}

matrix_t matrix_reversed_column(const matrix_t *matrix, uint32_t column) {
    assert(matrix);
    assert(column < matrix->columns);

    matrix_t reversed = matrix_copy(matrix);
    matrix_reverse_column(&reversed, column);
    return reversed;
}

void matrix_reverse_column(matrix_t *matrix, uint32_t column) {
    assert(matrix);
    assert(column < matrix->columns);

    double tmp;
    for (uint32_t row = 0; row < matrix->rows / 2; row++) {
        tmp = matrix_value(*matrix, row, column);
        matrix_value(*matrix, row, column) = matrix_value(*matrix, matrix->rows - row - 1, column);
        matrix_value(*matrix, matrix->rows - row - 1, column) = tmp;
    }
}

matrix_t matrix_reversed_columns(const matrix_t *matrix) {
    assert(matrix);

    matrix_t reversed = matrix_copy(matrix);
    matrix_reverse_columns(&reversed);
    return reversed;
}

void matrix_reverse_columns(matrix_t *matrix) {
    assert(matrix);

    double tmp;
    for (uint32_t column = 0; column < matrix->columns; column++) {
        for (uint32_t row = 0; row < matrix->rows / 2; row++) {
            tmp = matrix_value(*matrix, row, column);
            matrix_value(*matrix, row, column) = matrix_value(*matrix, matrix->rows - row - 1, column);
            matrix_value(*matrix, matrix->rows - row - 1, column) = tmp;
        }
    }
}

matrix_t matrix_rotated(const matrix_t *matrix) {
    assert(matrix);

    matrix_t rotated = matrix_copy(matrix);
    matrix_rotate(&rotated);
    return rotated;
}

void matrix_rotate(matrix_t *matrix) {
    assert(matrix);

    matrix_reverse_rows(matrix);
    matrix_transpose(matrix);
}

void matrix_destroy(matrix_t *matrix) {
    if (!matrix) {
        return;
    }

    matrix->columns = 0;
    matrix->rows = 0;
    free(matrix->values);
    matrix->values = NULL;
}

#undef matrix_value

#endif  // MATRIX_H_IMPLEMENTATION