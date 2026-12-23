#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 10), q = pick(1, 15), v = pick(0, 1) ? 20 : 1000000;
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << pick(0, v) << " ";
    cout << "\n";
    while (q--) {
        ll t = pick(1, 4), l = pick(0, n - 1), r = pick(l + 1, n);
        cout << t << " " << l << " " << (t == 3 ? pick(0, v) : r);
        if (t == 2) cout << " " << pick(1, v);
        cout << "\n";
    }
}
