#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + rng() % 10, dense = 1 + rng() % 9;
    vector<pair<int, int>> e;
    for (int u = 1; u <= n; ++u)
        for (int v = u + 1; v <= n; ++v)
            if (int(rng() % 10) < dense) e.push_back({u, v});
    cout << n << ' ' << e.size() << '\n';
    for (auto [u, v] : e) cout << u << ' ' << v << '\n';
}
