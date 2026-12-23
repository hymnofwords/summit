#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    string s;
    cin >> s;
    int n = s.size();
    auto per = [&](int l, int r) {
        for (int p = 1;; ++p) {
            bool ok = true;
            for (int i = l; i + p <= r; ++i) ok &= s[i] == s[i + p];
            if (ok) return p;
        }
    };
    vector<array<int, 3>> v;
    for (int l = 0; l < n; ++l)
        for (int r = l + 1; r < n; ++r) {
            int p = per(l, r);
            if (r - l + 1 < 2 * p) continue;
            if (l > 0 && s[l - 1] == s[l - 1 + p]) continue;
            if (r + 1 < n && s[r + 1] == s[r + 1 - p]) continue;
            v.push_back({l, r, p});
        }
    cout << v.size() << "\n";
    for (auto [l, r, p] : v) cout << l << " " << r << " " << p << "\n";
}
