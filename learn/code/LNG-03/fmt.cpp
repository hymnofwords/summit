// LNG-03.07 C++20 format: the settings travel with the value.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region fmt]
    double x = 2.0 / 3;
    cout << format("{:.3f} {}\n", x, x);             // three decimals, then the default
    cout << format("{:02}:{:02}\n", 7, 5);           // pad with zeros to two digits
    cout << format("{0} = {0:x} = {0:b}\n", 10);     // decimal, hexadecimal, binary
    // [endregion]
}
