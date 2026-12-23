#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<vector<ll>> a(n, vector<ll>(n));
    for (auto& row : a)
        for (ll& v : row) cin >> v;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll total = 0;
    do {
        ll term = 1;
        for (int i = 0; i < n; ++i) {
            term *= a[i][p[i]];
            for (int j = i + 1; j < n; ++j)
                if (p[i] > p[j]) term = -term;
        }
        total += term;
    } while (next_permutation(p.begin(), p.end()));
    ll m = 1000000007;
    cout << (total % m + m) % m << "\n";
}
