#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int d = R(1, 4), n = 2 * d + R(0, 3), k = R(0, 300);
    vector<ll> c(d), s(n);
    for (ll& x : c) x = R(-4, 4);
    for (int i = 0; i < n; ++i) {
        if (i < d) s[i] = R(0, 9);
        else
            for (int j = 0; j < d; ++j) s[i] = (s[i] + c[j] * s[i - 1 - j]) % 1000000007;
    }
    cout << n << " " << k << "\n";
    for (ll x : s) cout << x << " ";
    cout << "\n";
}
