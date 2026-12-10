#include <stdio.h>
#include <stdlib.h>
#include <math.h>

float* invMatrix(float* a, int n);

int main()
{
    float a[2][2] = {
        {1, 2},
        {3, 4}
    };

    int n = 2;

    float* inv = invMatrix(&a[0][0], n);

    if (inv == NULL)
    {
        printf("Inverse matrix does not exist or calculation failed.\n");
        return 0;
    }

    // 印出反矩陣
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%8.3f", *(inv + i * n + j));
        }
        printf("\n");
    }

    free(inv);

    return 0;
}

float* invMatrix(float* a, int n)
{
    if (a == NULL || n <= 0)
        return NULL;

    float* b = (float*)malloc(n * n * sizeof(float));
    float* inv = (float*)malloc(n * n * sizeof(float));

    if (b == NULL || inv == NULL)
    {
        free(b);
        free(inv);
        return NULL;
    }

    float temp, pivot, ratio;

    // 複製原矩陣，並建立單位矩陣
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            *(b + i * n + j) = *(a + i * n + j);

            if (i == j)
                *(inv + i * n + j) = 1;
            else
                *(inv + i * n + j) = 0;
        }
    }

    for (int i = 0; i < n; i++)
    {
        // 尋找絕對值最大的主元
        int row = i;

        for (int k = i + 1; k < n; k++)
        {
            if (fabs(b[k * n + i]) > fabs(b[row * n + i]))
                row = k;
        }

        // 判斷是否沒有反矩陣
        if (fabs(b[row * n + i]) < 0.000001)
        {
            free(b);
            free(inv);
            return NULL;
        }

        // 交換兩列 (row)
        for (int j = 0; j < n; j++)
        {
            temp = b[i * n + j];
            b[i * n + j] = b[row * n + j];
            b[row * n + j] = temp;

            temp = inv[i * n + j];
            inv[i * n + j] = inv[row * n + j];
            inv[row * n + j] = temp;
        }

        // 將主對角線元素變成 1
        pivot = b[i * n + i];

        for (int j = 0; j < n; j++)
        {
            b[i * n + j] /= pivot;
            inv[i * n + j] /= pivot;
        }

        // 將同一行(column)的其他元素變成 0
        for (int k = 0; k < n; k++)
        {
            if (k != i)
            {
                ratio = b[k * n + i];

                for (int j = 0; j < n; j++)
                {
                    b[k * n + j] -= ratio * b[i * n + j];
                    inv[k * n + j] -= ratio * inv[i * n + j];
                }
            }
        }
    }

    free(b);

    return inv;
}