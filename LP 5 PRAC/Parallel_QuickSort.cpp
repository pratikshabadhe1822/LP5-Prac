#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int compare(const void *a, const void *b)
{
    return (*(int*)a - *(int*)b);
}

void merge(int *a, int sizeA, int *b, int sizeB, int *result)
{
    int i = 0, j = 0, k = 0;

    while(i < sizeA && j < sizeB)
    {
        if(a[i] < b[j])
            result[k++] = a[i++];
        else
            result[k++] = b[j++];
    }

    while(i < sizeA)
        result[k++] = a[i++];

    while(j < sizeB)
        result[k++] = b[j++];
}

int main(int argc, char *argv[])
{
    int rank, size;
    int n = 100000;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int *data = NULL;
    int local_n = n / size;

    int *local_data = (int*)malloc(local_n * sizeof(int));

    if(rank == 0)
    {
        data = (int*)malloc(n * sizeof(int));

        srand(time(NULL));

        for(int i = 0; i < n; i++)
            data[i] = rand() % 10000;
    }

    double start = MPI_Wtime();

    MPI_Scatter(data, local_n, MPI_INT,
                local_data, local_n, MPI_INT,
                0, MPI_COMM_WORLD);

    qsort(local_data, local_n, sizeof(int), compare);

    int *gathered = NULL;

    if(rank == 0)
        gathered = (int*)malloc(n * sizeof(int));

    MPI_Gather(local_data, local_n, MPI_INT,
               gathered, local_n, MPI_INT,
               0, MPI_COMM_WORLD);

    if(rank == 0)
    {
        int *temp = (int*)malloc(n * sizeof(int));

        merge(gathered, n/2, gathered + n/2,
              n - n/2, temp);

        double end = MPI_Wtime();

        printf("Parallel Quicksort Time = %f seconds\n", end - start);

        free(temp);
        free(gathered);
        free(data);
    }

    free(local_data);

    MPI_Finalize();

    return 0;
}
