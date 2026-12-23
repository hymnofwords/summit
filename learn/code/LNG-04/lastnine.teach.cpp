// LNG-04.03 Example 3: the last nine digits of a product of many numbers.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region lastnine]
    const long long MOD = 1'000'000'000;   // the rest of a division by this is the last nine digits
    int n;
    cin >> n;
    long long result = 1;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        result = result * x % MOD;          // at most 999,999,999 · 10^9 before the %
    }
    cout << result << "\n";
    // [endregion]
}
