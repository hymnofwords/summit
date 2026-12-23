#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int d = R(0, 5), n = R(1, 12), mode = R(0, 3);
    vector<ll> c(d), s(n);
    for (ll& x : c) x = R(-3, 3);
    for (int i = 0; i < n; ++i) {
        if (i < d || mode == 0) s[i] = R(0, mode == 0 ? 2 : 9);
        else
            for (int j = 0; j < d; ++j) s[i] = (s[i] + c[j] * s[i - 1 - j]) % 1000000007;
    }
    cout << n << "\n";
    for (ll x : s) cout << x << " ";
    cout << "\n";
}
