// LNG-02.03 The same program with total moved outside solve: it is never reset.
// [region bug]
#include <bits/stdc++.h>
using namespace std;

long long total = 0;        // global: shared by all test cases

void solve() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        total += x;
    }
    cout << total << "\n";
}
// [endregion]

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}
