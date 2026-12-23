// LNG-02.03 Case numbers: main counts the test cases and passes the number to solve.
// [region cases]
#include <bits/stdc++.h>
using namespace std;

void solve(int caseNumber) {
    int n;
    cin >> n;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        total += x;
    }
    cout << "Case #" << caseNumber << ": " << total << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int i = 1; i <= t; i++) {
        solve(i);
    }
}
// [endregion]
