#include<iostream>
#include<omp.h>
using namespace std;

int main()
{
	int a[100], n;
	int sum = 0;
	int min, max;
	float avg ;
	
	cout<<"Enter the number of elements :"<<endl;
	cin>>n;
	
	cout<<"Enter the elements :"<<endl;
	for(int i =0; i<n; i++)
	{
		cin>>a[i];
	}
	
	#pragma omp parallel for reduction (+:sum)
	for(int i = 0;i<n; i++)
	{
		sum = sum +a[i];
	}
	
	max = a[0];
	min = a[0];
	
	#pragma omp parallel for reduction (max:max)
	for(int i=0; i<n ; i++)
	{
		if(a[i] > max)
		{
			max= a[i];
		}
	}
	
	#pragma omp parallel for reduction (min:min)
	for(int i =0; i<n; i++)
	{
		if(a[i] < min)
		{
			min= a[i];
		}	
	}
	
	avg = (float) sum/n;
	
	cout<<"Sum: "<<sum<<endl;
	cout<<"Max: "<<max<<endl;
	cout<<"Min: "<<min<<endl;
	cout<<"Average: "<<avg<<endl;
}
