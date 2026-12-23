#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll degree = pick(0, 6);
    cout << degree << "\n";
    for (int i = 0; i <= degree; ++i) cout << pick(-9, 9) << " ";
    ll a = pick(-3, 3);
    cout << "\n" << a << " " << pick(a, 4) << "\n" << pick(1, 10) << " " << pick(1, 10) << "\n";
}
