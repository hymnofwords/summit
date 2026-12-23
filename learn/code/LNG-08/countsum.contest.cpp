// LNG-08.02 Example 2 (contest): only check pairs where a[i] <= target (when values are non-negative).
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region countsum]
    int n;
    long long target;
    cin >> n >> target;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    long long ways = 0;
    for (int i = 0; i < n; i++) {
        long long need = target - a[i];
        for (int j = i + 1; j < n; j++) {
            if (a[j] == need) ways++;
        }
    }
    cout << ways << "\n";
    // [endregion]
}
