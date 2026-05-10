#include<iostream>
#include<omp.h>
#include<chrono>
#include<cstdlib>

using namespace std;
using namespace chrono;

class Operations{

public:

    void print_array(int arr[], int n){
        cout << "Array: ";
        for(int i = 0; i < n; i++){
            cout << arr[i] << " ";
        }
        cout << endl;
    }

    int serial_sum(int arr[], int n){
        int sum = 0;
        for(int i = 0; i < n; i++){
            sum += arr[i];
        }
        return sum;
    }

    int parallel_sum(int arr[], int n){
        int sum = 0;

        #pragma omp parallel for reduction(+ : sum)
        for(int i = 0; i < n; i++){
            sum += arr[i];
        }

        return sum;
    }

    float serial_average(int arr[], int n){
        int sum = 0;
        for(int i = 0; i < n; i++){
            sum += arr[i];
        }
        return (float)sum / n;
    }

    float parallel_average(int arr[], int n){
        int sum = 0;

        #pragma omp parallel for reduction(+ : sum)
        for(int i = 0; i < n; i++){
            sum += arr[i];
        }

        return (float)sum / n;
    }

};

int main(){

    int n = 10;
    int *arr = new int[n];

    for(int i = 0; i < n; i++){
        arr[i] = rand() % 10;
    }

    Operations op;

    // ✅ ONLY THIS (correct)
    op.print_array(arr, n);

    // SUM
    auto start = high_resolution_clock::now();
    cout << "Serial Sum: " << op.serial_sum(arr, n) << endl;
    auto end = high_resolution_clock::now();
    double time1 = duration<double>(end - start).count();
    cout << "Serial Sum Time: " << time1 << endl;

    start = high_resolution_clock::now();
    cout << "Parallel Sum: " << op.parallel_sum(arr, n) << endl;
    end = high_resolution_clock::now();
    double time2 = duration<double>(end - start).count();
    cout << "Parallel Sum Time: " << time2 << endl;

    cout << "SpeedUp: " << time1 / time2 << "\n\n";

    // AVERAGE
    start = high_resolution_clock::now();
    cout << "Serial Average: " << op.serial_average(arr, n) << endl;
    end = high_resolution_clock::now();
    double time3 = duration<double>(end - start).count();
    cout << "Serial Average Time: " << time3 << endl;

    start = high_resolution_clock::now();
    cout << "Parallel Average: " << op.parallel_average(arr, n) << endl;
    end = high_resolution_clock::now();
    double time4 = duration<double>(end - start).count();
    cout << "Parallel Average Time: " << time4 << endl;

    cout << "SpeedUp: " << time3 / time4 << "\n\n";

    delete[] arr;

    return 0;
}