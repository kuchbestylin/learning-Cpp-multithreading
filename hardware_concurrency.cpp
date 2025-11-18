#include <iostream>
#include <thread>

using namespace std;

int main()
{
    unsigned int concurrency = thread::hardware_concurrency();
    if (concurrency == 0)
    {
        cout << "Could not determine the number of concurrent threads supported." << endl;
    }
    else
    {
        cout << "Number of concurrent threads supported: " << concurrency << endl;
    }
    return 0;
}