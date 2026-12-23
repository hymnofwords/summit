#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll k = pick(1, 4);
    for (int z = 0; z < 2; ++z) {
        ll len = pick(1, z ? pick(1, 8) : 8);
        while (len--) cout << (char)('a' + pick(0, k - 1));
        cout << "\n";
    }
    for (int z = 0; z < 2; ++z) {
        ll n = pick(1, 8);
        cout << n << "\n";
        while (n--) cout << pick(-4, 4) << " ";
        cout << "\n";
    }
}
