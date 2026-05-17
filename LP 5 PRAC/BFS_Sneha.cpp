#include<iostream>
#include<omp.h>
using namespace std;

int main()
{
	int graph[10][10];
	int visited[10];
	int queue[10];
	int n, i, j;
	int front =0, rear =0;
	int start ;
	
	cout<<"Enter the number of vertices :"<<endl;
	cin>>n;
	
	cout<<"Enter the adjacency vertex:"<<endl;
	
	for(i=0; i<n; i++)
	{
		for(j=0; j<n; j++)
		{
			cin>>graph[i][j];
		}
	}
	
	for(i=0; i<n ; i++)
	{
		visited[i] = 0;
	}
	
	cout<<"Enetr the starting vertex :"<<endl;
	cin>>start;
	
	queue[rear++] = start;
	visited[start] = 1;
	
	cout<<"Parallel BFS traversal\n"<<endl;
	
	while(front < rear)
	{
		int current = queue[front++];
		
		cout<<current<<" ";
		#pragma omp parallel for
		
		for(i = 0; i< n; i++)
		{
			if(graph[current][i] == 1 && visited[i] == 0)
			{
				visited[i] = 1;
				
				#pragma omp critical
				{
					queue[rear++] = i;
				} 
			}
		}
	}
	
	return 0;
	
}
