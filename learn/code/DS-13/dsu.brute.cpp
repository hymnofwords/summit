#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<pair<int, int>> edges;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) { int a, b; cin >> a >> b; edges.push_back({a - 1, b - 1}); }
        else if (type == 2) { if (!edges.empty()) edges.pop_back(); }
        else {
            vector<int> label(n);
            iota(label.begin(), label.end(), 0);
            for (auto [a, b] : edges) {
                int from = label[a], to = label[b];
                for (int& x : label) if (x == from) x = to;
            }
            cout << set<int>(label.begin(), label.end()).size() << "\n";
        }
    }
}
