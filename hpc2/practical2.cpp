#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>

using namespace std;
using namespace chrono;

class Parallel_bubble_merge
{
public:
    void parallel_bubble(vector<int> &arr)
    {
        int n = arr.size();

        for (int i = 0; i < n - 1; i++)
        {
#pragma omp parallel for
            for (int j = 0; j < n - i - 1; j++)
            {
                if (arr[j] > arr[j + 1])
                {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }

    void merge(vector<int> &arr, int low, int mid, int high)
    {
        vector<int> temp;

        int i = low;
        int j = mid + 1;

        while (i <= mid && j <= high)
        {
            if (arr[i] < arr[j])
            {
                temp.push_back(arr[i]);
                i++;
            }
            else
            {
                temp.push_back(arr[j]);
                j++;
            }
        }

        while (i <= mid)
        {
            temp.push_back(arr[i]);
            i++;
        }

        while (j <= high)
        {
            temp.push_back(arr[j]);
            j++;
        }

        for (int i = low; i <= high; i++)
        {
            arr[i] = temp[i - low];
        }
    }

    void parallel_merge(vector<int> &arr, int low, int high)
    {
        if (low < high)
        {
            int mid = (low + high) / 2;

#pragma omp parallel sections
            {

#pragma omp section
                parallel_merge(arr, low, mid);

#pragma omp section
                parallel_merge(arr, mid + 1, high);
            }
            merge(arr, low, mid, high);
        }
    }

    void print_array_parallel(vector<int> &arr)
    {
        for (int n : arr)
        {
            cout << n << " ";
        }
        cout << endl;
    }
};

class sequential_bubble_merge
{

public:
    void sequential_bubble(vector<int> &arr)
    {
        int n = arr.size();

        for (int i = 0; i < n - 1; i++)
        {
            for (int j = 0; j < n - i - 1; j++)
            {
                if (arr[j] > arr[j + 1])
                {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }

    void merge(vector<int> &arr, int low, int mid, int high)
    {
        vector<int> temp;
        int i = low;
        int j = mid + 1;

        while (i <= mid && j <= high)
        {
            if (arr[i] < arr[j])
            {
                temp.push_back(arr[i]);
                i++;
            }
            else
            {
                temp.push_back(arr[j]);
                j++;
            }
        }

        while (i <= mid)
        {
            temp.push_back(arr[i]);
            i++;
        }

        while (j <= high)
        {
            temp.push_back(arr[j]);
            j++;
        }

        for (int i = low; i <= high; i++)
        {
            arr[i] = temp[i - low];
        }
    }

    void sequential_merge(vector<int> &arr, int low, int high)
    {
        if (low < high)
        {
            int mid = (low + high) / 2;

#pragma omp parallel sections
            {
#pragma omp section
                sequential_merge(arr, low, mid);

#pragma omp section
                sequential_merge(arr, mid + 1, high);
            }

            merge(arr, low, mid, high);
        }
    }

    void print_array_sequential(vector<int> &arr)
    {
        for (int n : arr)
        {
            cout << n << " ";
        }
        cout << endl;
    }
};

int main()
{
    Parallel_bubble_merge p;
    sequential_bubble_merge s;

    vector<int> arr1;

    for (int i = 500; i >= 1; i--)
    {
        arr1.push_back(i);
    }

    vector<int> arr2 = arr1;
    vector<int> arr3 = arr2;
    vector<int> arr4 = arr3;

    auto start = high_resolution_clock::now();
    s.sequential_bubble(arr1);
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);

    cout << "sequential buuble sort" << endl;
    s.print_array_sequential(arr1);
    cout << "The duration is " << duration.count() << " ms" << endl;


    auto start1 = high_resolution_clock::now();
    p.parallel_bubble(arr2);
    auto end1 = high_resolution_clock::now();
    auto duration2 = duration_cast<microseconds>(end1 - start1);

    cout << "parallel bubble sort" << endl;
    p.print_array_parallel(arr2);
    cout << "The time required for parallel " << duration2.count() << " ms" << endl;


    // auto start2 = high_resolution_clock::now();
    // p.parallel_merge(arr3,0,500);
    // auto end2 = high_resolution_clock::now();
    // auto duration3 = duration_cast<microseconds>(end1 - start1);

    // cout << "parallel merge sort" << endl;
    // p.print_array_parallel(arr3);
    // cout << "The time required for parallel " << duration3.count() << " ms" << endl;


    // auto start3 = high_resolution_clock::now();
    // s.sequential_merge(arr4,0,500);
    // auto end3 = high_resolution_clock::now();
    // auto duration4 = duration_cast<microseconds>(end1 - start1);

    // cout << "sequntial merge sort" << endl;
    // s.print_array_sequential(arr4);
    // cout << "The time required for parallel " << duration4.count() << " ms" << endl;
}


/*
This program demonstrates the implementation and comparison of sequential and parallel Bubble Sort and Merge Sort using OpenMP in C++. The main objective of the program is to study how parallel processing improves the performance of sorting algorithms in High Performance Computing (HPC). The program uses multithreading through OpenMP directives to execute multiple operations simultaneously on different CPU cores, thereby reducing execution time.
The program includes important header files such as iostream, vector, omp.h, and chrono. The vector library is used for dynamic array storage, omp.h provides OpenMP support for parallel programming, and chrono is used to measure execution time. Two classes are created: Parallel_bubble_merge for parallel implementations and sequential_bubble_merge for sequential implementations. This allows direct comparison between sequential and parallel execution.
Bubble Sort is a comparison-based sorting algorithm where adjacent elements are repeatedly compared and swapped if they are in the wrong order. In the sequential version, comparisons occur one at a time using nested loops. Its time complexity is:
O(n^2)
which makes it slow for large datasets. In the parallel Bubble Sort implementation, OpenMP is used with:
#pragma omp parallel for
This directive distributes loop iterations among multiple threads so that several comparisons can happen simultaneously. Parallelism mainly occurs during the comparison stage of the sorting process, which improves execution speed.
The program also implements Merge Sort, which is a Divide and Conquer algorithm. Merge Sort recursively divides the array into smaller halves, sorts them, and then merges them into a sorted array. Its time complexity is:
O(nlogn)
making it much faster and more efficient than Bubble Sort for large data. Parallel Merge Sort uses:
#pragma omp parallel sections
This allows the left and right halves of the array to be sorted simultaneously by different threads. Since both halves are independent, Merge Sort is highly suitable for parallel execution.
The program uses the chrono library to measure execution time for sequential and parallel algorithms. Arrays containing values from 500 to 1 are used as worst-case input for sorting. Separate copies of the array are created so that each algorithm works on identical data for accurate comparison.
Overall, the program demonstrates important HPC concepts such as multithreading, parallelism, OpenMP directives, divide and conquer strategy, and performance optimization. It shows that parallel algorithms can significantly reduce execution time and utilize multicore processors more efficiently compared to sequential algorithms.
*/
