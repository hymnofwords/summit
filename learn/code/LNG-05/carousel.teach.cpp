// LNG-05.02 Example 2: from horse h, go m places (backwards if negative) on a ring of k horses.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region carousel]
    long long k, h, m;
    cin >> k >> h >> m;
    long long place = (h - 1 + m % k) % k;     // from -(k-1) to k-1
    if (place < 0) place += k;
    cout << place + 1 << "\n";
    // [endregion]
}
