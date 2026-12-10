#include "matrix.h"
#include <stdlib.h>

/**
 * Multiplies two row-major matrices A (rowsA x colsA) and B (colsA x colsB).
 * Returns a newly allocated rowsA x colsB matrix, or NULL on invalid input
 * or allocation failure. The caller is responsible for freeing the result.
 */
float* matrixMultiply(float* a, float* b, int rowsA, int colsA, int colsB) {
    if (a == NULL || b == NULL || rowsA <= 0 || colsA <= 0 || colsB <= 0) {
        return NULL;
    }

    size_t total = (size_t)rowsA * (size_t)colsB;
    float* result = (float*)calloc(total, sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; i < rowsA; i++) {
        for (int k = 0; k < colsA; k++) {
            float aik = a[(size_t)i * colsA + k];
            for (int j = 0; j < colsB; j++) {
                result[(size_t)i * colsB + j] += aik * b[(size_t)k * colsB + j];
            }
        }
    }

    return result;
}
