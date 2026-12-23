#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<ll>> g(n, vector<ll>(m));
    for (auto& row : g)
        for (ll& x : row) cin >> x;
    for (auto& row : g) cout << min_element(row.begin(), row.end()) - row.begin() << " ";
    cout << "\n";
}
