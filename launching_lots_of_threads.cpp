#include <iostream>
#include <future>
#include <thread>
#include <chrono>
#include <vector>

using namespace std;

mutex cout_mutex;

int work(int id)
{
    // Simulate some work
    unique_lock<mutex> lock(cout_mutex);
    cout << "Thread " << id << " is working." << endl;
    lock.unlock();
    return id * id;
}

int main()
{
    vector<shared_future<int>> futures;
    for (int i = 0; i < (int)thread::hardware_concurrency(); i++)
    {
        shared_future<int> result = async(launch::async, work, i);
        futures.push_back(result);
    }
    
    for (size_t i = 0; i < futures.size(); i++)
    {
        cout << "Result from thread " << i << ": " << futures[i].get() << endl;
    }

    return 0;
}