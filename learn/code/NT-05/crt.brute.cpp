#include <bits/stdc++.h>
using namespace std;
int main() {
    int k;
    cin >> k;
    vector<pair<long long, long long>> c(k);
    long long l = 1;
    for (auto& [s, n] : c) { cin >> s >> n; l = lcm(l, n); }
    for (long long x = 0; x < l; ++x) {
        bool ok = true;
        for (auto [s, n] : c) ok &= x % n == s % n;
        if (ok) { cout << x << " " << l << "\n"; return 0; }
    }
    cout << -1 << "\n";
}
