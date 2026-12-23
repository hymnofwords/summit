#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<pair<int, int>> edges;
    while (q--) {
        int t, a, b;
        cin >> t;
        if (t == 3) {
            vector<int> lab(n);
            iota(lab.begin(), lab.end(), 0);
            for (auto [x, y] : edges) {
                int from = lab[x], to = lab[y];
                for (int& v : lab) if (v == from) v = to;
            }
            cout << set<int>(lab.begin(), lab.end()).size() << "\n";
            continue;
        }
        cin >> a >> b;
        pair<int, int> e = minmax(a - 1, b - 1);
        if (t == 1) edges.push_back(e);
        else {
            auto it = find(edges.begin(), edges.end(), e);
            if (it != edges.end()) edges.erase(it);
        }
    }
}
