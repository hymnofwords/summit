#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    int n, k, m;
    cin >> n >> k >> m;
    vector<string> p(m);
    for (auto& x : p) cin >> x;
    ll total = 1, count = 0;
    for (int i = 0; i < n; ++i) total *= k;
    for (ll code = 0; code < total; ++code) {
        string s;
        for (ll i = 0, c = code; i < n; ++i, c /= k) s += (char)('a' + c % k);
        bool ok = true;
        for (auto& x : p) ok &= s.find(x) == string::npos;
        count += ok;
    }
    cout << count % 1000000007 << "\n";
}
