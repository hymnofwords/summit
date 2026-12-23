#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<long long> w(n);
    for (auto& x : w) cin >> x;
    vector<pair<int, int>> e(n - 1);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    long long best = 0;
    for (int s = 0; s < (1 << n); ++s) {
        bool ok = true;
        for (auto [a, b] : e) if (s >> a & 1 && s >> b & 1) ok = false;
        if (!ok) continue;
        long long t = 0;
        for (int i = 0; i < n; ++i) if (s >> i & 1) t += w[i];
        best = max(best, t);
    }
    cout << best << "\n";
}
