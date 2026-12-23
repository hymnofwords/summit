#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        vector<ll> part(a.begin() + l - 1, a.begin() + r);
        sort(part.begin(), part.end());
        cout << part[k - 1] << "\n";
    }
}
