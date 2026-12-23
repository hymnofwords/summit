// LNG-06.07 Example 2, contest version: start at the smaller number and go half of the gap.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region average]
    long long a, b;
    cin >> a >> b;
    long long lo = min(a, b), hi = max(a, b);
    cout << lo + (hi - lo) / 2 << "\n";
    // [endregion]
}
