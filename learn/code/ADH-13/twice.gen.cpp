#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 40), k = pick(1, n), c = 1;
    for (ll i = 1; i <= k; ++i) c = c * (n - k + i) / i;
    cout << pick(0, c - 1) << " " << n << " " << k << "\n";
    set<ll> h;
    while (h.size() < 5) h.insert(pick(0, 51));
    vector<ll> v(h.begin(), h.end());
    shuffle(v.begin(), v.end(), rng);
    for (ll z : v) cout << z << " ";
    cout << "\n";
}
