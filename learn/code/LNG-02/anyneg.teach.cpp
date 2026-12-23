// LNG-02.03 "Any negative?": t test cases; each gives n, then n integers. Print YES if at least one is
// negative, otherwise NO. Limits: 1 <= t <= 10^4, 1 <= n, sum of n <= 2*10^5, |x| <= 10^9.
// [region anyneg]
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    bool negative = false;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;           // read every number, even when the answer is already known
        if (x < 0) negative = true;
    }
    cout << (negative ? "YES" : "NO") << "\n";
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
