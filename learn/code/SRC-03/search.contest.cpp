#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    int q; cin >> q;
    while (q--) {
        long long x; cin >> x;
        // [region snippet]
        int lo = 0, hi = n - 1, pos = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (a[mid] == x) { pos = mid; break; }
            if (a[mid] < x) lo = mid + 1; else hi = mid - 1;
        }
        // [endregion]
        cout << pos << '\n';
    }
}
