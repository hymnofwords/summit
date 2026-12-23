#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    ll all = 1, count = 0;
    for (int i = 0; i < n; ++i) all *= k;
    for (ll code = 0; code < all; ++code) {
        string s(n, 'a');
        ll c = code;
        for (int i = 0; i < n; ++i) s[i] += c % k, c /= k;
        bool repeats = false;
        for (int d = 1; d < n; ++d)
            if (n % d == 0 && s.substr(d) + s.substr(0, d) == s) repeats = true;
        count += !repeats;
    }
    cout << count % 1000000007 << "\n";
}
