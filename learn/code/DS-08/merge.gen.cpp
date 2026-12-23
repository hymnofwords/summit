#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = 1 + rng() % 30;
    int kind = rng() % 3;   // 0: tiny values with many ties, 1: mostly negative, 2: up to +-10^9
    auto val = [&]() -> long long {
        if (kind == 0) return (long long)(rng() % 7) - 3;
        if (kind == 1) return (long long)(rng() % 12) - 10;
        return (long long)(rng() % 2000000001ULL) - 1000000000LL;
    };
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << val() << (i + 1 < n ? ' ' : '\n');
    int q = 1 + rng() % 40;
    cout << q << "\n";
    for (int t = 0; t < q; t++) {
        int kindOp = rng() % 3;
        if (kindOp == 0) { cout << "set " << rng() % n << ' ' << val() << "\n"; continue; }
        int l = rng() % n, r = rng() % n; if (l > r) swap(l, r);
        cout << (kindOp == 1 ? "min " : "best ") << l << ' ' << r << "\n";
    }
}
