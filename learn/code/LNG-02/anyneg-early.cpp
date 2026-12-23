// LNG-02.03 "Any negative?" that stops reading as soon as it finds a negative number.
#include <bits/stdc++.h>
using namespace std;

// [region early]
void solve() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if (x < 0) {
            cout << "YES\n";
            return;         // BUG: the rest of this test case is never read
        }
    }
    cout << "NO\n";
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
