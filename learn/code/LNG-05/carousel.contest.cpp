// LNG-05.02 Example 2 in one line.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region carousel]
    long long k, h, m;
    cin >> k >> h >> m;
    cout << ((h - 1 + m) % k + k) % k + 1 << "\n";
    // [endregion]
}
