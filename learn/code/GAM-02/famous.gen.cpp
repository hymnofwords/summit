#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    cout << pick(0, 25) << " " << pick(0, 25) << " " << pick(1, 3) << " ";
    ll piles = pick(1, 4);
    cout << piles << "\n";
    while (piles--) cout << pick(0, 5) << " ";
    ll n = pick(1, 9);
    cout << "\n" << pick(0, 11) << " " << n << "\n";
    for (int i = 1; i < n; ++i) cout << pick(0, i - 1) << " ";
    cout << "\n";
}
