#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 8), v = pick(1, 8);
    cout << n << " " << pick(0, 25) << "\n";
    for (int i = 0; i < n; ++i) cout << pick(0, v) << " ";
    cout << "\n";
}
