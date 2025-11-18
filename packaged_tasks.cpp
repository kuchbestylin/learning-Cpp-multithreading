#include <iostream>
#include <thread>
#include <future>
#include <iomanip>

using namespace std;

double calculatePi(int terms)
{
    double pi = 0.0;

    if(terms < 1)
    {
        throw runtime_error("Number of terms must be at least 1");
    }

    for (int k = 0; k < terms; ++k)
    {
        pi += (k % 2 == 0 ? 1.0 : -1.0) / (2.0 * k + 1.0);
    }
    return pi * 4.0;
}

int main()
{
    packaged_task<double(int)> task(calculatePi);
    future<double> piFuture = task.get_future();
    thread t1(move(task), 0);

    try
    {
        cout << setprecision(15) << "Pi val: " << piFuture.get() << endl;
    }
    catch(exception& e)
    {
        cout << e.what() << '\n';
    }
    
    t1.join();
    return 0;
}