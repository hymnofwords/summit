#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> c(m);
    for (auto& [a, b] : c) cin >> a >> b;
    bool any = false;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        auto holds = [&](int l) { return ((mask >> (l / 2)) & 1) != (l & 1); };
        for (auto [a, b] : c) ok &= holds(a) || holds(b);
        any |= ok;
    }
    cout << (any ? "YES" : "NO") << "\n";
}
