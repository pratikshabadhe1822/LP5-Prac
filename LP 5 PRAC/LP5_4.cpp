//%%writefile vector_add.cu

#include <stdio.h>
#include <cuda.h>

#define N 1000

__global__ void vectorAdd(int *A, int *B, int *C) {

    int i = threadIdx.x;

    if(i < N) {
        C[i] = A[i] + B[i];
    }
}

int main() {

    int A[N], B[N], C[N];

    int *d_A, *d_B, *d_C;

    for(int i = 0; i < N; i++) {
        A[i] = i;
        B[i] = i * 2;
    }

    cudaMalloc((void**)&d_A, N*sizeof(int));
    cudaMalloc((void**)&d_B, N*sizeof(int));
    cudaMalloc((void**)&d_C, N*sizeof(int));

    cudaMemcpy(d_A, A, N*sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, B, N*sizeof(int), cudaMemcpyHostToDevice);

    vectorAdd<<<1, N>>>(d_A, d_B, d_C);

    cudaMemcpy(C, d_C, N*sizeof(int), cudaMemcpyDeviceToHost);

    printf("Vector Addition Result:\n");

    for(int i = 0; i < 10; i++) {
        printf("%d + %d = %d\n", A[i], B[i], C[i]);
    }

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}

//!nvcc vector_add.cu -o vector_add

//!./vector_add
