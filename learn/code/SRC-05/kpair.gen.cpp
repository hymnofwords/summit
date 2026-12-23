#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 8), m = pick(1, 8), v = pick(0, 3) ? 6 : 1000000000;
    cout << n << " " << m << " " << pick(1, n * m) << "\n";
    for (int i = 0; i < n; ++i) cout << pick(-v, v) << " ";
    cout << "\n";
    for (int i = 0; i < m; ++i) cout << pick(-v, v) << " ";
    cout << "\n";
}
