#include <iostream>
#include <future>
#include <thread>
#include <chrono>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

double calculatePi(int terms, int startIndex, int step)
{
    double pi = 0.0;

    for (int i = startIndex; i < terms; i += step)
    {
        pi += (i % 2 == 0 ? 1.0 : -1.0) / (2.0 * i + 1.0);
    }

    return pi * 4.0;
}

int main()
{
    vector<shared_future<double>> futures;
    const int CONCURRENCY = (int)thread::hardware_concurrency();

    auto start = chrono::high_resolution_clock::now();
    for (int i = 0; i < CONCURRENCY; i++)
    {
        shared_future<double> result = async(launch::async, calculatePi, 1E7, i, CONCURRENCY);
        futures.push_back(result);
    }
    
    double pi = 0.0;

    for (auto f : futures)
    {
        pi += f.get();
    }
    {
        auto end = chrono::high_resolution_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(end - start).count();
        cout << "Elapsed time: " << elapsed << " milliseconds" << endl;

        cout << setprecision(15) << "PI: " << M_PI << endl;
        cout << "Calculated PI: " << setprecision(15) << pi << endl;
    }

    return 0;
}