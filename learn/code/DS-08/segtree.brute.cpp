// Reference: a plain array, summed element by element.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> a(n); for (auto& v : a) cin >> v;
    int q; cin >> q;
    while (q--) { string op; long long x, y; cin >> op >> x >> y; if (op == "set") a[x] = y; else { long long s = 0; for (long long i = x; i <= y; i++) s += a[i]; cout << s << '\n'; } }
}
