#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// does w(j, i), defined for 0 <= j <= i <= n, satisfy the quadrangle inequality?
// Checking neighbouring squares is enough.
bool quadrangle(const vector<vector<ll>>& w) {
    int n = w.size();
    for (int j = 0; j + 1 < n; ++j)
        for (int i = j + 1; i + 1 < n; ++i)
            if (w[j][i] + w[j + 1][i + 1] > w[j][i + 1] + w[j + 1][i]) return false;
    return true;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<vector<ll>> w(n, vector<ll>(n, 0));
    for (int j = 0; j < n; ++j)
        for (int i = j; i < n; ++i) cin >> w[j][i];
    cout << (quadrangle(w) ? "YES" : "NO") << "\n";
}
