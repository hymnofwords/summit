#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (int i = k - 1; i < n; ++i) {
        int lo = INT_MAX, hi = INT_MIN;
        for (int j = i - k + 1; j <= i; ++j) { lo = min(lo, a[j]); hi = max(hi, a[j]); }
        cout << hi - lo << (i + 1 < n ? " " : "\n");
    }
}
