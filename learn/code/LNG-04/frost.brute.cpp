// LNG-04.04 Check: the largest q with q * n <= sum, found by binary search.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, x, s = 0; cin >> n; for (int i = 0; i < n; i++) { cin >> x; s += x; }
    long long lo = -2'000'000'000, hi = 2'000'000'000;
    while (lo < hi) { long long m = lo + (hi - lo + 1) / 2; if (m * n <= s) lo = m; else hi = m - 1; }
    cout << lo << "\n";
}
