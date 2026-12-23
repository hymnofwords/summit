#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    while (q--) {
        int l, r, best = 0;
        cin >> l >> r;
        set<int> s(a.begin() + l, a.begin() + r + 1);
        for (int v : s) {
            int k = 0;
            while (s.count(v + k)) ++k;
            best = max(best, k);
        }
        cout << best << " ";
    }
    cout << "\n";
}
