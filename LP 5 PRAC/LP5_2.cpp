#include <iostream>
#include <omp.h>

using namespace std;

// Bubble Sort Sequential
void bubbleSortSequential(int arr[], int n) {

    for(int i = 0; i < n - 1; i++) {

        for(int j = 0; j < n - i - 1; j++) {

            if(arr[j] > arr[j + 1]) {

//                int temp = arr[j];
//                arr[j] = arr[j + 1];
//                arr[j + 1] = temp;
				swap(arr[j], arr[j+1]);
            }
        }
    }
}

// Bubble Sort Parallel
void bubbleSortParallel(int a[], int n) {

//    for(int i = 0; i < n; i++) {
//
//        #pragma omp parallel for
//        for(int j = 0; j < n - 1; j++) {
//
//            if(arr[j] > arr[j + 1]) {
//
//                int temp = arr[j];
//                arr[j] = arr[j + 1];
//                arr[j + 1] = temp;
//            }
//        }
//    }
//}
  for(int i = 0; i < n; i++)
    {
        // Even Phase
        #pragma omp parallel for 
        for(int j = 0; j < n - 1; j += 2)
        {
            if(a[j] > a[j + 1])
            {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }

        // Odd Phase
        #pragma omp parallel for 
        for(int j = 1; j < n - 1; j += 2)
        {
            if(a[j] > a[j + 1])
            {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

// Merge Function
void merge(int arr[], int low, int mid, int high) {

    int i = low;
    int j = mid + 1;
    int k = 0;

    int temp[100];

    while(i <= mid && j <= high) {

        if(arr[i] < arr[j]) {
            temp[k++] = arr[i++];
        }
        else {
            temp[k++] = arr[j++];
        }
    }

    while(i <= mid) {
        temp[k++] = arr[i++];
    }

    while(j <= high) {
        temp[k++] = arr[j++];
    }

    for(i = low, k = 0; i <= high; i++, k++) {
        arr[i] = temp[k];
    }
}

// Sequential Merge Sort
void mergeSortSequential(int arr[], int low, int high) {

    if(low < high) {

        int mid = (low + high) / 2;

        mergeSortSequential(arr, low, mid);
        mergeSortSequential(arr, mid + 1, high);

        merge(arr, low, mid, high);
    }
}

// Parallel Merge Sort
void mergeSortParallel(int arr[], int low, int high) {

    if(low < high) {

        int mid = (low + high) / 2;

        #pragma omp parallel sections
        {

            #pragma omp section
            {
                mergeSortParallel(arr, low, mid);
            }

            #pragma omp section
            {
                mergeSortParallel(arr, mid + 1, high);
            }
        }

        merge(arr, low, mid, high);
    }
}

// Display Array
void display(int arr[], int n) {

    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    cout << endl;
}

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr1[100], arr2[100], arr3[100], arr4[100];

    cout << "Enter elements:\n";

    for(int i = 0; i < n; i++) {

        cin >> arr1[i];

        arr2[i] = arr1[i];
        arr3[i] = arr1[i];
        arr4[i] = arr1[i];
    }

    double start, end;

    // Sequential Bubble Sort
    start = omp_get_wtime();

    bubbleSortSequential(arr1, n);

    end = omp_get_wtime();

    cout << "\nSequential Bubble Sort:\n";
    display(arr1, n);

    cout << "Time: " << end - start << " seconds\n";

    // Parallel Bubble Sort
    start = omp_get_wtime();

    bubbleSortParallel(arr2, n);

    end = omp_get_wtime();

    cout << "\nParallel Bubble Sort:\n";
    display(arr2, n);

    cout << "Time: " << end - start << " seconds\n";

    // Sequential Merge Sort
    start = omp_get_wtime();

    mergeSortSequential(arr3, 0, n - 1);

    end = omp_get_wtime();

    cout << "\nSequential Merge Sort:\n";
    display(arr3, n);

    cout << "Time: " << end - start << " seconds\n";

    // Parallel Merge Sort
    start = omp_get_wtime();

    mergeSortParallel(arr4, 0, n - 1);

    end = omp_get_wtime();

    cout << "\nParallel Merge Sort:\n";
    display(arr4, n);

    cout << "Time: " << end - start << " seconds\n";

    return 0;
}
