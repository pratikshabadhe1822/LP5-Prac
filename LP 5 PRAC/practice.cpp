#include <stdio.h>
#include <omp.h>

void sequentialBFS(int graph[10][10], int n, int start){

	int visited[10] = {0};
	int queue[10];
	
	int front = 0;
	int rear = 0;
	
	queue[rear++] = start;
	visited[start] = 1;
	
	printf("\nSequential BFS : ");
	
	while(front < rear){
		int current = queue[front++];
		
		printf("%d ", current);
		
		for(int i=0; i<n; i++){
			if(graph[current][i] == 1 && visited[i] == 0){
				visited[i] = 1;
				queue[rear++] = i;
			}
		}
	}
	
	
}

void parallelBFS(int graph[10][10], int n, int start){
	int visited[10] = {0};
	int queue[10];
	
	int front = 0;
	int rear = 0;
	
	visited[start] = 1;
	queue[rear++] = start;
	printf("\nParallel BFS : ");
	while(front < rear){
		int current = queue[front++];
		printf("%d", current);
		#pragma omp parallel for
		for(int i=0; i<n; i++){
			if(graph[current][i] == 1 && visited[i] == 0){
				visited[i] = 1;
				
				#pragma omp critical
				{
					queue[rear++] = i;	
				}
				
			}
		}
	}
}

int main(){
	int graph[10][10];
	int n;
	int start;
	
	printf("Enter number of vertices : ");
	scanf("%d", &n);
	
	printf("Enter adjacency matrix : ");
	for(int i=0; i<n; i++){
		for(int j=0; j<n; j++){
			scanf("%d", &graph[i][j]);
		}
	}
	
	printf("Enter starting vertex : ");
	scanf("%d", &start);
	
	double startTime = omp_get_wtime();
	sequentialBFS(graph, n, start);
	double endTime = omp_get_wtime();
	
	printf("\nTime : (Sequential) %f", endTime-startTime);
	
	
	double startTimeParallel = omp_get_wtime();
	parallelBFS(graph, n, start);
	double endTimeParallel = omp_get_wtime();
	
	printf("\nTime : (Parallel) %f", endTimeParallel-startTimeParallel);
	
	return 0;
}
