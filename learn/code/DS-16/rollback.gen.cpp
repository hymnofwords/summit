#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 16), q = pick(1, 16);
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << pick(1, n) << " ";
    cout << "\n";
    while (q--) {
        ll l = pick(0, n - 1);
        cout << l << " " << pick(l, n - 1) << "\n";
    }
}
