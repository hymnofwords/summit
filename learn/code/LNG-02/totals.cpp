// LNG-02.03 "Daily totals": t test cases; each gives n, then n integers. Print the sum of each test case.
// Limits: 1 <= t <= 10^4, 1 <= n, sum of n <= 2*10^5, |x| <= 10^9.
// [region totals]
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    long long total = 0;    // inside solve: starts at 0 for every test case
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        total += x;
    }
    cout << total << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}
// [endregion]
