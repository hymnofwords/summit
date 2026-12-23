// LNG-08.05 Example 1 (contest): guard k > n and use i + k <= n so subtraction cannot underflow.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region rain]
    int n, k;
    cin >> n >> k;
    vector<long long> rain(n);
    for (int i = 0; i < n; i++) cin >> rain[i];
    long long bestSum = LLONG_MIN;
    int bestStart = 0;
    for (int i = 0; i + k <= n; i++) {
        long long sum = 0;
        for (int d = 0; d < k; d++) sum += rain[i + d];
        if (sum > bestSum) { bestSum = sum; bestStart = i; }
    }
    cout << bestSum << " " << (bestStart + 1) << " " << (bestStart + k) << "\n";
    // [endregion]
}
