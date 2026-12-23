#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 14), wide = pick(1, 14);
    cout << n << " " << pick(1, 6) << "\n";
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    shuffle(id.begin(), id.end(), rng);
    for (ll i = 1; i < n; ++i) cout << id[pick(max(0LL, i - wide), i - 1)] << " " << id[i] << "\n";
}
