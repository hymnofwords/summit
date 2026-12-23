// Reference: the library functions.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> a(n); for (auto& v : a) cin >> v;
    int q; cin >> q;
    while (q--) { long long x; cin >> x; cout << lower_bound(a.begin(), a.end(), x) - a.begin() << ' ' << upper_bound(a.begin(), a.end(), x) - a.begin() << '\n'; }
}
