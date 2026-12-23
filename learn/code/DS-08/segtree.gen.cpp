#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = 1 + rng() % 33;
    long long cap = rng() % 2 ? 10 : 1000000000LL;
    auto val = [&]() { return (long long)(rng() % (2 * cap + 1)) - cap; };
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << val() << (i + 1 < n ? ' ' : '\n');
    int q = 1 + rng() % 40;
    cout << q << "\n";
    for (int t = 0; t < q; t++) {
        if (rng() % 2) { cout << "set " << rng() % n << ' ' << val() << "\n"; }
        else { int l = rng() % n, r = rng() % n; if (l > r) swap(l, r); cout << "sum " << l << ' ' << r << "\n"; }
    }
}
