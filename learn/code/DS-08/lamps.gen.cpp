#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = 1 + rng() % 30;
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << rng() % 2 << (i + 1 < n ? ' ' : '\n');
    int q = 1 + rng() % 40;
    cout << q << "\n";
    for (int t = 0; t < q; t++) {
        if (rng() % 2) cout << "flip " << rng() % n << "\n";
        else { int l = rng() % n, r = rng() % n; if (l > r) swap(l, r); cout << "count " << l << ' ' << r << "\n"; }
    }
}
