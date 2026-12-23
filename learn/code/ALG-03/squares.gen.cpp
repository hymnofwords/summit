#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 10), v = pick(0, 1) ? 30 : 5000, base = pick(0, 1) ? 1 : 71;
    cout << n << "\n";
    for (int i = 0; i < n; ++i) cout << (base > 1 && pick(0, 1) ? base * pick(1, 70) : pick(1, v)) << " ";
    cout << "\n" << pick(2, 11) << "\n";
}
