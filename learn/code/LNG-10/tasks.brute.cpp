// Reference for tasks.*: each answer computed the slowest, most direct way (O(n^2) where natural).
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<long long> a(n); for (auto& x : a) cin >> x;
    long long g; cin >> g;
    long long s = 0; for (int i = 0; i < n; i++) s += a[i];
    int mx = -1, mn = -1;
    for (int i = 0; i < n && mx < 0; i++) { bool ok = true; for (int j = 0; j < n; j++) if (a[j] > a[i]) ok = false; if (ok) mx = i; }
    for (int i = 0; i < n && mn < 0; i++) { bool ok = true; for (int j = 0; j < n; j++) if (a[j] < a[i]) ok = false; if (ok) mn = i; }
    int cnt = 0; for (int i = 0; i < n; i++) cnt += a[i] >= g;
    int first = -1; for (int i = n - 1; i >= 0; i--) if (a[i] >= g) first = i;
    bool up = true; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (a[j] < a[i]) up = false;
    int best = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) { bool all = true; for (int k = i; k <= j; k++) if (a[k] < g) all = false; if (all) best = max(best, j - i + 1); }
    cout << s << "\n" << a[mx] << " " << mx << "\n" << a[mn] << " " << mn << "\n" << cnt << "\n" << first << "\n" << (up ? "YES" : "NO") << "\n" << best << "\n";
    for (int i = n - 1; i >= 0; i--) cout << a[i] << (i ? " " : "\n");
}
