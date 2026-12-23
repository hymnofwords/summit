// LNG-05.04 Two wrong ways to use ceil.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region bug]
    long long n = 31, seats = 8;
    cout << ceil(n / seats) << " " << ceil(1.0 * n / seats) << "\n";
    n = 100'000'000'000'000'001, seats = 10;
    cout << (long long)ceil(1.0 * n / seats) << " " << (n + seats - 1) / seats << "\n";
    // [endregion]
}
