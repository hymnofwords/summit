#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 15), q = pick(1, 20);
    cout << n << " " << q << "\n";
    while (q--) {
        ll t = pick(1, 3);
        if (t == 1) {
            ll l = pick(0, n - 1);
            cout << "1 " << l << " " << pick(l + 1, n) << " " << pick(0, 4) << "\n";
        } else if (t == 2) cout << "2 " << pick(0, 4) << "\n";
        else cout << "3 " << pick(0, n - 1) << "\n";
    }
}
