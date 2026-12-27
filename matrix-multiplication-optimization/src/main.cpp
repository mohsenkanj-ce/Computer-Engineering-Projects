#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include "matrix_multiply.h"

using namespace std;
using namespace chrono;

int main()
{
    vector<int> sizes = { 16, 32, 64, 128, 256, 512 };

    for (int N : sizes)
    {
        vector<vector<int>> A(N, vector<int>(N));
        vector<vector<int>> B(N, vector<int>(N));
        vector<vector<int>> C(N, vector<int>(N));

        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                A[i][j] = rand() % 10;
                B[i][j] = rand() % 10;
            }
        }

        auto start = high_resolution_clock::now();

        multiplyMatrix(A, B, C, N);

        auto stop = high_resolution_clock::now();

        auto duration = duration_cast<microseconds>(stop - start);

        cout << "Matrix Size: " << N
            << "x" << N
            << " Time: "
            << duration.count()
            << " us" << endl;
    }

    return 0;
}