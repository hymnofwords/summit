// Reference for merge.*: a plain array. The minimum and its count by one scan;
// the best run by trying every start and every end.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> a(n); for (auto& v : a) cin >> v;
    int q; cin >> q;
    while (q--) {
        string op; long long x, y; cin >> op >> x >> y;
        if (op == "set") { a[x] = y; continue; }
        if (op == "min") {
            long long m = a[x]; int c = 0;
            for (long long i = x; i <= y; i++) m = min(m, a[i]);
            for (long long i = x; i <= y; i++) c += a[i] == m;
            cout << m << ' ' << c << '\n';
        } else {
            long long best = a[x];
            for (long long i = x; i <= y; i++) { long long s = 0; for (long long j = i; j <= y; j++) { s += a[j]; best = max(best, s); } }
            cout << best << '\n';
        }
    }
}
