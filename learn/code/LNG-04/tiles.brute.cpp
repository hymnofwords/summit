// LNG-04.05 Check: binary search with whole numbers only.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        long long x, lo = 0, hi = 2'000'000'000; cin >> x;
        while (lo < hi) { long long m = (lo + hi + 1) / 2; if (m * m <= x) lo = m; else hi = m - 1; }
        cout << lo << "\n";
    }
}
