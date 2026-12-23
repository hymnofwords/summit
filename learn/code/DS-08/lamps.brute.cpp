// Reference: count by scanning.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<int> s(n); for (auto& v : s) cin >> v;
    int q; cin >> q;
    while (q--) { string op; cin >> op; if (op == "flip") { int i; cin >> i; s[i] ^= 1; } else { int l, r; cin >> l >> r; int c = 0; for (int i = l; i <= r; i++) c += s[i]; cout << c << '\n'; } }
}
