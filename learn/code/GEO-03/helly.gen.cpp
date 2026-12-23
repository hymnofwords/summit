#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 6), size = pick(1, 8);
    vector<int> xs(13);
    iota(xs.begin(), xs.end(), -6);
    shuffle(xs.begin(), xs.end(), rng);
    cout << n << "\n";
    for (int i = 0; i < n; ++i) {
        ll lo = pick(-8, 8);
        cout << xs[i] << " " << lo << " " << lo + pick(0, size) << "\n";
    }
}
