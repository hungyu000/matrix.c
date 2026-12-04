#ifndef Matrix_h
#define Matrix_h

float*matrixAdd(float* a, float* b, int rows, int cols);
float*elementWiseMultiply(float* a, float* b, int rows, int cols);
float*transpose(float* a, int rows, int cols);
float*matrixMultiply(float* a, float* b, int rowsA, int colsA, int colsB);
float*determinant(float* a, int n);
float*adjoint(float* a, int n);
float*invMatrix(float* a, int n);
float*pseudoInverse(float* a, int rows, int cols);

#endif//Ma


 