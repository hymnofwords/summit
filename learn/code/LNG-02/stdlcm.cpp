// LNG-02.05 The library's std::lcm does not check for overflow.
// [region stdlcm]
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a = 1000000000000000000, b = 999999999999999999;
    cout << lcm(a, b) << "\n";      // the true lcm has 36 digits
}
// [endregion]
