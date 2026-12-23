// LNG-08.05 Example 1 (teaching): best k-day rainfall window (0-based loops, 1-based inclusive output).
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region rain]
    int n, k;
    cin >> n >> k;                      // 1 <= k <= n
    vector<long long> rain(n);
    for (int i = 0; i < n; i++) cin >> rain[i];

    long long bestSum = -1;
    int bestStart = 0;
    for (int start = 0; start <= n - k; start++) {   // <= includes the last window!
        long long sum = 0;
        for (int j = start; j < start + k; j++) {    // [start, start + k) has k items
            sum += rain[j];
        }
        if (sum > bestSum) {            // strict > keeps the earliest tie
            bestSum = sum;
            bestStart = start;
        }
    }
    cout << bestSum << " " << (bestStart + 1) << " " << (bestStart + k) << "\n";
    // [endregion]
}
