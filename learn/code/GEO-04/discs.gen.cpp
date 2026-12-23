#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll n = pick(1, 7), size = pick(1, 6);
    cout << n << "\n";
    while (n--) cout << pick(-size, size) << " " << pick(-size, size) << " " << pick(1, 5) << "\n";
}
