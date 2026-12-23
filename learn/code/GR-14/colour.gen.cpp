#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll l = pick(1, 6), r = pick(1, 6), p = pick(1, 4);
    vector<pair<ll, ll>> e;
    for (ll i = 0; i < l; ++i) for (ll j = 0; j < r; ++j) if (pick(1, 4) <= p) e.push_back({i, j});
    shuffle(e.begin(), e.end(), rng);
    cout << l << " " << r << " " << e.size() << "\n";
    for (auto [u, v] : e) cout << u << " " << v << "\n";
    ll n = pick(1, 8), z = pick(1, 4);
    e.clear();
    for (ll i = 0; i < n; ++i) for (ll j = i + 1; j < n; ++j) if (pick(1, 5) <= z) e.push_back({i, j});
    cout << n << " " << e.size() << "\n";
    for (auto [u, v] : e) cout << u << " " << v << "\n";
}
