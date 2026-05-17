#include <mpi.h>
#include <iostream>
#include <algorithm>

using namespace std;

// Sequential QuickSort
void quicksort(int arr[], int low, int high)
{
    if(low < high)
    {
        int pivot = arr[high];
        int i = low - 1;

        for(int j = low; j < high; j++)
        {
            if(arr[j] < pivot)
            {
                i++;
                swap(arr[i], arr[j]);
            }
        }

        swap(arr[i + 1], arr[high]);

        int pi = i + 1;

        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main(int argc, char* argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n = 16;

    int arr[16] = {12, 4, 7, 9, 1, 15, 3, 8,
                   10, 5, 2, 14, 6, 11, 13, 16};

    int chunk = n / size;

    int local_arr[chunk];

    double start, end;

    start = MPI_Wtime();

    // Scatter data to all processes
    MPI_Scatter(arr, chunk, MPI_INT,
                local_arr, chunk, MPI_INT,
                0, MPI_COMM_WORLD);

    // Local sorting
    quicksort(local_arr, 0, chunk - 1);

    // Gather sorted chunks
    int gathered[n];

    MPI_Gather(local_arr, chunk, MPI_INT,
               gathered, chunk, MPI_INT,
               0, MPI_COMM_WORLD);

    end = MPI_Wtime();

    if(rank == 0)
    {
        // Final sorting after gathering
        quicksort(gathered, 0, n - 1);

        cout << "Sorted Array:\n";

        for(int i = 0; i < n; i++)
        {
            cout << gathered[i] << " ";
        }

        cout << "\n\nExecution Time: "
             << end - start << " seconds\n";
    }

    MPI_Finalize();

    return 0;
}
