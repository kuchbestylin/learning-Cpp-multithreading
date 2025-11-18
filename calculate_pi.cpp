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
    promise<double> piPromise;
    
    auto do_calculation = [&](int terms)
    {
        try
        {
            auto result = calculatePi(terms);
            piPromise.set_value(result);
        }
        catch(...)
        {
            piPromise.set_exception(current_exception());
        }
        
    };

    thread t1 (do_calculation, 0);
    
    try
    {
        future<double> piFuture = piPromise.get_future();
        cout << "Pi val: " << piFuture.get() << endl;
    }
    catch(const std::exception& e)
    {
        cout << "Exception " << e.what() << endl;
    }
    
    t1.join();

    return 0;
}