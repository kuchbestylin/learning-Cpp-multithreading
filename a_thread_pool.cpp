#include <iostream>
#include <future>
#include <thread>
#include <chrono>
#include <vector>

using namespace std;

mutex cout_mutex;

#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>

using namespace std;

template <typename T>
class blocking_queue
{
private:
    mutex mtx;
    condition_variable cv_full;
    int _max_size;
    queue<T> data_queue;
public:
    blocking_queue(int size = 10) : _max_size(size)
    {
        
    }
    void push(const T& item)
    {
        unique_lock<mutex> lock(mtx);
        cv_full.wait(lock, [this]() { return (int)data_queue.size() < _max_size; });
        data_queue.push(item);
        lock.unlock();
        cv_full.notify_all();
    }

    T peek() 
    { 
        unique_lock<mutex> lock(mtx);
        cv_full.wait(lock, [this]() { return !data_queue.empty(); });
        T item = data_queue.front();
        return item; 
    }

    void pop() 
    { 
        unique_lock<mutex> lock(mtx);
        cv_full.wait(lock, [this]() { return !data_queue.empty(); });
        data_queue.pop();
        lock.unlock();
        cv_full.notify_all();
    }
};

int work(int id)
{
    // Simulate some work
    unique_lock<mutex> lock(cout_mutex);
    cout << "Thread " << id << " is working." << endl;
    lock.unlock();

    int seconds = rand() % 3 + 1;
    this_thread::sleep_for(chrono::seconds(seconds));

    return id * id;
}

int main()
{
    blocking_queue<shared_future<int>> futures(2);
    
    thread t([&futures]() {
        for (int i = 0; i < 20; i++)
        {
            shared_future<int> fut = async(launch::async, work, i);
            futures.push(fut);
        }
    });
    
    for (int i = 0; i < 20; i++)
    {
        shared_future<int> fut = futures.peek();
        int result = fut.get();
        futures.pop();
        cout << "Result from thread " << i << ": " << result << endl;
    }

    t.join();

    return 0;
}