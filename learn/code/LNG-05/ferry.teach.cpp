// LNG-05.04 Example 2: ferries leave at 0, k, 2k, ...; first one at or after minute t, and the wait.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region ferry]
    long long t, k;
    cin >> t >> k;
    long long leaves = (t + k - 1) / k * k;
    cout << leaves << " " << leaves - t << "\n";
    // [endregion]
}
