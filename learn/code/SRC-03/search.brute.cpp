// Reference: look at every element from left to right.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> a(n); for (auto& x : a) cin >> x;
    int q; cin >> q;
    while (q--) { long long x; cin >> x; int pos = -1; for (int i = 0; i < n; i++) if (a[i] == x) { pos = i; break; } cout << pos << '\n'; }
}
