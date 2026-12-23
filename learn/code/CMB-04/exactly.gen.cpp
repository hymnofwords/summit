#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 6);
    vector<int> v(2 * n);
    iota(v.begin(), v.end(), 1);
    shuffle(v.begin(), v.end(), rng);
    cout << n << "\n";
    for (int i = 0; i < 2 * n; ++i) cout << v[i] << (i + 1 == n ? "\n" : " ");
    ll m = pick(1, 6);
    cout << "\n" << m << "\n";
    while (m--) cout << pick(1, 9) << " ";
    cout << "\n";
}
