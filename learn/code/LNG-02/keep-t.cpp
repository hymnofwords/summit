// LNG-02.03 A single-test problem ("print the sum of n numbers") solved in the template,
// but the line "cin >> t;" was not deleted. The first number of the input is taken as t.
#include <bits/stdc++.h>
using namespace std;

// [region keept]
void solve() {
    int n = 0;
    cin >> n;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long x = 0;
        cin >> x;
        total += x;
    }
    cout << total << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;               // should have been deleted: this problem has a single test case
    while (t--) {
        solve();
    }
}
// [endregion]
