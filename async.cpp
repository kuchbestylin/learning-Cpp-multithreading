#include <iostream>
#include <thread>
#include <future>

using namespace std;


int main()
{
    auto work = [](int id) -> int
    {
        for (size_t i = 0; i < 5; i++)
        {
            cout << id << " says hello" << endl;
            this_thread::sleep_for(chrono::seconds(1));
        }
        
        return id * 7;
    };
    
    future<int> f1 = async(launch::async, work, 5);
    future<int> f2 = async(launch::async, work, 10);
    future<int> f3 = async(launch::async, work, 15);

    cout << "Result from f1: " << f1.get() << endl;
    cout << "Result from f2: " << f2.get() << endl;
    cout << "Result from f3: " << f3.get() << endl;
}