#include <iostream>
#include <vector>
#include <chrono>
#include <omp.h>

using namespace std;
using namespace chrono;


void bubbleSort(vector<int> &arr)
{
    int n = arr.size();
    for(int i = 0; i < n-1; i++)
    {
        for(int j = 0; j < n-i-1; j++)
        {
            if(arr[j] > arr[j+1])
                swap(arr[j], arr[j+1]);
        }
    }
}


void oddEvenSort(vector<int> &arr)
{
    int n = arr.size();
    bool sorted = false;

    while(!sorted)
    {
        sorted = true;

        
        #pragma omp parallel for
        for(int i = 1; i < n-1; i += 2)
        {
            if(arr[i] > arr[i+1])
            {
                swap(arr[i], arr[i+1]);
                sorted = false;
            }
        }

        
        #pragma omp parallel for
        for(int i = 0; i < n-1; i += 2)
        {
            if(arr[i] > arr[i+1])
            {
                swap(arr[i], arr[i+1]);
                sorted = false;
            }
        }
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
    bubbleSort(temp);
    auto end = high_resolution_clock::now();

    cout << "\nSequential Bubble Sort:\n";
    printVector(temp);
    double t1 = duration<double>(end-start).count();
    cout << "Time: " << t1 << endl;

    
    temp = arr;
    start = high_resolution_clock::now();
    oddEvenSort(temp);
    end = high_resolution_clock::now();

    cout << "\nParallel Bubble Sort:\n";
    printVector(temp);
    double t2 = duration<double>(end-start).count();
    cout << "Time: " << t2 << endl;

    cout << "SpeedUp: " << t1/t2 << endl;

    return 0;
}