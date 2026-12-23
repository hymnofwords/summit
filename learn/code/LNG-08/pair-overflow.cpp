// LNG-08.02 Story bug: n * (n - 1) / 2 overflows 32-bit int when n = 100000.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int n = 100000;
    cout << n * (n - 1) / 2 << "\n";         // int overflow!
    cout << 1LL * n * (n - 1) / 2 << "\n";   // safe in long long
    // [endregion]
}
