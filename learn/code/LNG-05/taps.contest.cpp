// LNG-05.03 Example 1, the product first, then one compound division by the whole sum.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region taps]
    long long a, b;
    cin >> a >> b;
    long long minutes = a * b;
    minutes /= a + b;                  // the whole right side first: minutes / (a + b)
    cout << minutes << "\n";
    // [endregion]
}
