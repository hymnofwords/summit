#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 10), wide = pick(1, 10), q = pick(1, 10);
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << pick(-5, 15) << " ";
    cout << "\n";
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    shuffle(id.begin(), id.end(), rng);
    for (ll i = 1; i < n; ++i) cout << id[pick(max(0LL, i - wide), i - 1)] << " " << id[i] << "\n";
    while (q--) {
        if (pick(0, 1)) cout << "1 " << pick(0, n - 1) << " " << pick(-5, 15) << "\n";
        else cout << "2 " << pick(0, n - 1) << "\n";
    }
}
