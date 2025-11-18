#include <iostream>
#include <thread>
#include <chrono>
#include <condition_variable>

using namespace std;

int main()
{
    condition_variable cv;
    mutex mtx;
    bool ready = false;
    auto task = [&]()
    {
        this_thread::sleep_for(chrono::seconds(2));
        unique_lock<mutex> lock(mtx);
        ready = true;
        lock.unlock();
        cv.notify_one();
    };

    thread t1(task);
        
    unique_lock<mutex> lock(mtx);
    cv.wait(lock, [&ready]() { return ready; });
    cout << "Ready: " << boolalpha << ready << endl;
        
    t1.join();  
    return 0;
}