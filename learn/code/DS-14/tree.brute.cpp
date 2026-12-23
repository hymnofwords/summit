#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> parent(n, -1), colour(n);
    for (int v = 1; v < n; ++v) cin >> parent[v], --parent[v];
    for (int& c : colour) cin >> c;
    for (int r = 0; r < n; ++r) {
        set<int> s;
        for (int v = 0; v < n; ++v)
            for (int u = v; u >= 0; u = parent[u])
                if (u == r) { s.insert(colour[v]); break; }
        cout << s.size() << " ";
    }
    cout << "\n";
}
