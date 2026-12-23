#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Edge { int u, v, lo, hi; };
int n, m;
vector<Edge> es;
bool go(int i, vector<int>& bal) {
    if (i == m) return all_of(bal.begin(), bal.end(), [](int b) { return b == 0; });
    for (int x = es[i].lo; x <= es[i].hi; ++x) {
        bal[es[i].u] -= x, bal[es[i].v] += x;
        bool r = go(i + 1, bal);
        bal[es[i].u] += x, bal[es[i].v] -= x;
        if (r) return true;
    }
    return false;
}
int main() {
    cin >> n >> m;
    es.resize(m);
    for (auto& e : es) cin >> e.u >> e.v >> e.lo >> e.hi;
    vector<int> bal(n, 0);
    cout << (go(0, bal) ? "YES" : "NO") << "\n";
}
