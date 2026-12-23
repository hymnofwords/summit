#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<vector<ll>> v(1, vector<ll>(n));
    for (auto& x : v[0]) cin >> x;
    while (q--) {
        int type, k, pos;
        cin >> type >> k >> pos;
        if (type == 1) { ll value; cin >> value; auto a = v[k]; a[pos - 1] = value; v.push_back(a); }
        else cout << v[k][pos - 1] << "\n";
    }
}
