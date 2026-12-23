#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        multiset<int> m(a.begin() + l - 1, a.begin() + r);
        cout << *next(m.begin(), k - 1) << "\n";
    }
}
