// LNG-03.07 What cout prints for decimal numbers when you set nothing.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region defaults]
    cout << 3.14159265358979 << "\n";
    cout << 1234567.891 << "\n";
    cout << 0.000012345678 << "\n";
    cout << 2.50 << " " << 2.0 << "\n";
    cout << 1000000.0 << " " << 999999.0 << "\n";
    cout << 10.0 / 4 << " " << 10 / 4 << "\n";
    // [endregion]
}
