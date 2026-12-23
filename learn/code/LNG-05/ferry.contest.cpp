// LNG-05.04 Example 2, the wait first.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region ferry]
    long long t, k;
    cin >> t >> k;
    long long wait = (k - t % k) % k;
    cout << t + wait << " " << wait << "\n";
    // [endregion]
}
