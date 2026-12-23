// Reference for descend.*: a plain array, scanned from the left.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> a(n); for (auto& v : a) cin >> v;
    int q; cin >> q;
    while (q--) {
        string op; cin >> op;
        if (op == "set") { int i; long long v; cin >> i >> v; a[i] = v; }
        else if (op == "kth") {
            long long k; cin >> k; long long run = 0; int ans = -1;
            for (int i = 0; i < n; i++) { run += a[i]; if (run >= k) { ans = i; break; } }
            cout << ans << '\n';
        } else if (op == "first") {
            long long x; int p; cin >> x >> p; int ans = -1;
            for (int i = p; i < n; i++) if (a[i] >= x) { ans = i; break; }
            cout << ans << '\n';
        } else {
            int u, v; cin >> u >> v;
            cout << (min_element(a.begin(), a.end()) - a.begin()) << '\n';
        }
    }
}
