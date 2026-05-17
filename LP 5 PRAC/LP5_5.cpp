//%%writefile matrix_mul.cu

#include <stdio.h>
#include <cuda.h>

#define N 3

__global__ void matrixMul(int A[N][N], int B[N][N], int C[N][N]) {

    int row = threadIdx.y;
    int col = threadIdx.x;

    int sum = 0;

    for(int k = 0; k < N; k++) {
        sum += A[row][k] * B[k][col];
    }

    C[row][col] = sum;
}

int main() {

    int A[N][N] = {
        {1,2,3},
        {4,5,6},
        {7,8,9}
    };

    int B[N][N] = {
        {1,2,1},
        {2,1,2},
        {1,2,1}
    };

    int C[N][N];

    int (*d_A)[N], (*d_B)[N], (*d_C)[N];

    cudaMalloc((void**)&d_A, sizeof(A));
    cudaMalloc((void**)&d_B, sizeof(B));
    cudaMalloc((void**)&d_C, sizeof(C));

    cudaMemcpy(d_A, A, sizeof(A), cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, B, sizeof(B), cudaMemcpyHostToDevice);

    dim3 threads(N, N);

    matrixMul<<<1, threads>>>(d_A, d_B, d_C);

    cudaMemcpy(C, d_C, sizeof(C), cudaMemcpyDeviceToHost);

    printf("Matrix Multiplication Result:\n");

    for(int i = 0; i < N; i++) {

        for(int j = 0; j < N; j++) {
            printf("%d ", C[i][j]);
        }

        printf("\n");
    }

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}

//!nvcc matrix_mul.cu -o matrix_mul

//!./matrix_mul
