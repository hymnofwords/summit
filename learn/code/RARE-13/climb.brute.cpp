#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> edges(m);
    for (auto& [a, b, w] : edges) cin >> a >> b >> w;
    vector<int> side(n);
    for (int& s : side) cin >> s;
    auto value = [&] {
        ll c = 0;
        for (auto [a, b, w] : edges)
            if (side[a] != side[b]) c += w;
        return c;
    };
    for (bool moved = true; moved;) {
        moved = false;
        for (int v = 0; v < n && !moved; ++v) {
            ll before = value();
            side[v] ^= 1;
            if (value() > before) moved = true;
            else side[v] ^= 1;
        }
    }
    cout << value() << "\n";
    for (int s : side) cout << s << " ";
    cout << "\n";
}
