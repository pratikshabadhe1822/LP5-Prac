
#include<iostream>
#include <omp.h>
using namespace std;

int graph[10][10], visited[10], n;

void dfs(int node)
{
    int i;

    cout<< node <<" ";
    visited[node] = 1;

    #pragma omp parallel for
    for(i = 0; i < n; i++)
    {
        if(graph[node][i] == 1 && visited[i] == 0)
        {
            dfs(i);
        }
    }
}

int main()
{
    int i, j, start;

    cout<<"Enter number of vertices: "<<endl;
    cin>>n;

    cout<<"Enter adjacency matrix:\n"<<endl;

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            cin>>graph[i][j];
        }
    }

    for(i = 0; i < n; i++)
    {
        visited[i] = 0;
    }

    cout<<"Enter starting vertex: " <<endl;
    cin>>start;

    cout<<"\nDFS Traversal:\n"<<endl;

    dfs(start);

    return 0;
}
