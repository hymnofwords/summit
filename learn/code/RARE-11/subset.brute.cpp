#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
int main() {
    int n;
    cin >> n;
    vector<int> f(1 << n), g(1 << n);
    for (int& x : f) cin >> x;
    for (int& x : g) cin >> x;
    for (int s = 0; s < (1 << n); ++s) {
        ll sum = 0;
        for (int t = 0; t < (1 << n); ++t)
            if ((t & s) == t) sum = (sum + (ll)f[t] * g[s ^ t]) % MOD;
        cout << sum << " ";
    }
    cout << "\n";
}
