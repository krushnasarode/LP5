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

    int serial_min(int arr[], int n){
        int min_val = arr[0];
        for(int i = 1; i < n; i++){
            if(arr[i] < min_val){
                min_val = arr[i];
            }
        }
        return min_val;
    }

    int parallel_min(int arr[], int n){
        int min_val = arr[0];

        #pragma omp parallel for reduction(min : min_val)
        for(int i = 1; i < n; i++){
            if(arr[i] < min_val){
                min_val = arr[i];
            }
        }

        return min_val;
    }

    int serial_max(int arr[], int n){
        int max_val = arr[0];
        for(int i = 1; i < n; i++){
            if(arr[i] > max_val){
                max_val = arr[i];
            }
        }
        return max_val;
    }

    int parallel_max(int arr[], int n){
        int max_val = arr[0];

        #pragma omp parallel for reduction(max : max_val)
        for(int i = 1; i < n; i++){
            if(arr[i] > max_val){
                max_val = arr[i];
            }
        }

        return max_val;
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

    // MIN
    auto start = high_resolution_clock::now();
    cout << "Serial Min: " << op.serial_min(arr, n) << endl;
    auto end = high_resolution_clock::now();
    double time5 = duration<double>(end - start).count();
    cout << "Serial Min Time: " << time5 << endl;

    start = high_resolution_clock::now();
    cout << "Parallel Min: " << op.parallel_min(arr, n) << endl;
    end = high_resolution_clock::now();
    double time6 = duration<double>(end - start).count();
    cout << "Parallel Min Time: " << time6 << endl;

    cout << "SpeedUp: " << time5 / time6 << "\n\n";

    // MAX
    start = high_resolution_clock::now();
    cout << "Serial Max: " << op.serial_max(arr, n) << endl;
    end = high_resolution_clock::now();
    double time7 = duration<double>(end - start).count();
    cout << "Serial Max Time: " << time7 << endl;

    start = high_resolution_clock::now();
    cout << "Parallel Max: " << op.parallel_max(arr, n) << endl;
    end = high_resolution_clock::now();
    double time8 = duration<double>(end - start).count();
    cout << "Parallel Max Time: " << time8 << endl;

    cout << "SpeedUp: " << time7 / time8 << endl;

    delete[] arr;

    return 0;
}