// LNG-08.05 Story bug: i < n - k misses the final window [n - k .. n - 1].
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int n, k;
    cin >> n >> k;
    vector<long long> rain(n);
    for (int i = 0; i < n; i++) cin >> rain[i];
    long long bestSum = -1;
    int bestStart = 0;
    for (int start = 0; start < n - k; start++) {   // BUG: < instead of <=
        long long sum = 0;
        for (int j = start; j < start + k; j++) sum += rain[j];
        if (sum > bestSum) { bestSum = sum; bestStart = start; }
    }
    cout << bestSum << " " << (bestStart + 1) << " " << (bestStart + k) << "\n";
    // [endregion]
}
