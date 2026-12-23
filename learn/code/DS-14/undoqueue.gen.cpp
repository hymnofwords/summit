#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 7), m = pick(1, 24);
    cout << n << " " << m << "\n";
    while (m--) {
        ll a = pick(0, n - 1), b = pick(0, n - 1);
        if (pick(0, 9) && n > 1) while (b == a) b = pick(0, n - 1);
        cout << a << " " << b << "\n";
    }
}
