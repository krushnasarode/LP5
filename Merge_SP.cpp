#include <iostream>
#include <vector>
#include <chrono>
#include <omp.h>

using namespace std;
using namespace chrono;


void merge(vector<int> &arr, int left, int mid, int right)
{
    vector<int> temp;
    int i = left, j = mid+1;

    while(i <= mid && j <= right)
    {
        if(arr[i] < arr[j])
            temp.push_back(arr[i++]);
        else
            temp.push_back(arr[j++]);
    }

    while(i <= mid) temp.push_back(arr[i++]);
    while(j <= right) temp.push_back(arr[j++]);

    for(int k = 0; k < temp.size(); k++)
        arr[left+k] = temp[k];
}


void sequentialMergeSort(vector<int> &arr, int left, int right)
{
    if(left < right)
    {
        int mid = (left + right)/2;

        sequentialMergeSort(arr, left, mid);
        sequentialMergeSort(arr, mid+1, right);

        merge(arr, left, mid, right);
    }
}


void parallelMergeSort(vector<int> &arr, int left, int right)
{
    if(left < right)
    {
        int mid = (left + right)/2;

        #pragma omp parallel sections
        {
            #pragma omp section
            parallelMergeSort(arr, left, mid);

            #pragma omp section
            parallelMergeSort(arr, mid+1, right);
        }

        merge(arr, left, mid, right);
    }
}


void printVector(vector<int> &arr)
{
    for(int x : arr)
        cout << x << " ";
    cout << endl;
}

int main()
{
    vector<int> arr(20);

    for(int i = 0; i < 20; i++)
        arr[i] = rand() % 100;

    vector<int> temp;

    cout << "Original Array:\n";
    printVector(arr);

    
    temp = arr;
    auto start = high_resolution_clock::now();
    sequentialMergeSort(temp, 0, temp.size()-1);
    auto end = high_resolution_clock::now();

    cout << "\nSequential Merge Sort:\n";
    printVector(temp);
    double t1 = duration<double>(end-start).count();
    cout << "Time: " << t1 << endl;


    temp = arr;
    start = high_resolution_clock::now();
    parallelMergeSort(temp, 0, temp.size()-1);
    end = high_resolution_clock::now();

    cout << "\nParallel Merge Sort:\n";
    printVector(temp);
    double t2 = duration<double>(end-start).count();
    cout << "Time: " << t2 << endl;

    cout << "SpeedUp: " << t1/t2 << endl;

    return 0;
}

