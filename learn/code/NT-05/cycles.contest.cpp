#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const long long MOD = 1000000007;
// the number of applications of p (0-based) needed to restore every position, mod MOD
long long orderOf(const vector<int>& p) {
    int n = p.size();
    vector<bool> seen(n, false);
    map<int, int> best;                             // prime -> highest power seen in a cycle length
    for (int i = 0; i < n; ++i) {
        if (seen[i]) continue;
        int len = 0;
        for (int v = i; !seen[v]; v = p[v]) seen[v] = true, ++len;
        for (int q = 2; 1LL * q * q <= len; ++q) {
            int e = 0;
            while (len % q == 0) len /= q, ++e;
            if (e) best[q] = max(best[q], e);
        }
        if (len > 1) best[len] = max(best[len], 1);
    }
    long long result = 1;
    for (auto [q, e] : best)
        while (e--) result = result * q % MOD;
    return result;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int& x : p) cin >> x, --x;
    cout << orderOf(p) << "\n";
}
