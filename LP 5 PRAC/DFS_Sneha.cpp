#include<iostream>
#include<omp.h>

using namespace std;

int graph[10][10], visited[10], n;

// ---------------- Sequential DFS ----------------
void dfsSequential(int node)
{
    cout << node << " ";
    visited[node] = 1;

    for(int i = 0; i < n; i++)
    {
        if(graph[node][i] == 1 && visited[i] == 0)
        {
            dfsSequential(i);
        }
    }
}

// ---------------- Parallel DFS ----------------
void dfsParallel(int node)
{
    cout << node << " ";
    visited[node] = 1;

    #pragma omp parallel for
    for(int i = 0; i < n; i++)
    {
        if(graph[node][i] == 1)
        {
            bool shouldVisit = false;

            #pragma omp critical
            {
                if(visited[i] == 0)
                {
                    visited[i] = 1;
                    shouldVisit = true;
                }
            }

            if(shouldVisit)
            {
                dfsParallel(i);
            }
        }
    }
}

int main()
{
    int start;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter adjacency matrix:\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            cin >> graph[i][j];
        }
    }

    cout << "Enter starting vertex: ";
    cin >> start;

    // ---------------- Sequential DFS ----------------
    for(int i = 0; i < n; i++)
    {
        visited[i] = 0;
    }

    double seq_start = omp_get_wtime();

    cout << "\nSequential DFS Traversal:\n";
    dfsSequential(start);

    double seq_end = omp_get_wtime();

    cout << "\nSequential Execution Time: "
         << seq_end - seq_start << " seconds\n";

    // ---------------- Parallel DFS ----------------
    for(int i = 0; i < n; i++)
    {
        visited[i] = 0;
    }

    double par_start = omp_get_wtime();

    cout << "\nParallel DFS Traversal:\n";
    dfsParallel(start);

    double par_end = omp_get_wtime();

    cout << "\nParallel Execution Time: "
         << par_end - par_start << " seconds\n";

    return 0;
}
