#include <iostream>
using namespace std;

void countdown(int n) {
    int local = n * 10;                                   // every call has its own copy
    if (n == 0) { cout << "base case reached\n"; return; }
    cout << "going down: n = " << n << ", local = " << local << "\n";
    countdown(n - 1);
    cout << "coming up:  n = " << n << ", local = " << local << "\n";   // still the same values
}

int main() { countdown(3); }
