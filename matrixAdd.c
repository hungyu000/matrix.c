#include "matrix.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

float* matrixAdd(float* a, float* b, int rows, int cols) {
    if (a == NULL || b == NULL || rows <= 0 || cols <= 0) {
        return NULL;
    }

    size_t rowCount = (size_t)rows;
    size_t colCount = (size_t)cols;
    if (rowCount > SIZE_MAX / colCount) {
        return NULL;
    }

    size_t total = rowCount * colCount;
    if (total > SIZE_MAX / sizeof(float)) {
        return NULL;
    }

    float* result = (float*)malloc(total * sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < total; ++i) {
        result[i] = a[i] + b[i];
    }

    return result;
}
