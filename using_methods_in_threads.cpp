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
        cout << "Pushed item: " << item << endl;
        lock.unlock();
        cv_full.notify_all();
    }

    T peek() 
    { 
        unique_lock<mutex> lock(mtx);
        cv_full.wait(lock, [this]() { return !data_queue.empty(); });
        T item = data_queue.front();
        cout << "Peek item: " << item << endl;
        return item; 
    }

    T pop() 
    { 
        unique_lock<mutex> lock(mtx);
        cv_full.wait(lock, [this]() { return !data_queue.empty(); });
        T item = data_queue.pop();
        cout << "Pop item: " << item << endl;
        lock.unlock();
        cv_full.notify_all();
        return item; 
    }
};


int main()
{
    blocking_queue<int> queue(5);

    thread t1([&]()
    {
        for (int i = 0; i < 10; ++i)
        {
            queue.push(i);
        }
    }); 
    thread t2([&]()
    {
        for (int i = 0; i < 10; ++i)
        {
            queue.pop();
        }
    });

    t1.join();
    t2.join();

    return 0;
}