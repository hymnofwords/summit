#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> road(m);
    for (auto& [a, b] : road) cin >> a >> b;
    vector<int> order(m);
    for (int& x : order) cin >> x;
    vector<int> parent(n + 1);
    iota(parent.begin(), parent.end(), 0);
    auto find = [&](int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    };
    for (int i = m - 1; i >= 0; --i) {            // add the closures back, last one first
        auto [a, b] = road[order[i] - 1];
        parent[find(a)] = find(b);
        if (find(1) == find(n)) { cout << i + 1 << "\n"; return 0; }
    }
    cout << 0 << "\n";
}
