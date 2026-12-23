#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = 1 + rng() % 30;
    int kind = rng() % 3;   // 0: zeros and ones, 1: values 0..5, 2: values up to 10^9
    auto val = [&]() -> long long {
        if (kind == 0) return rng() % 2;
        if (kind == 1) return rng() % 6;
        return rng() % 1000000001ULL;
    };
    long long cap = kind == 2 ? 1000000000LL * 31 : 6 * 31;
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << val() << (i + 1 < n ? ' ' : '\n');
    int q = 1 + rng() % 40;
    cout << q << "\n";
    for (int t = 0; t < q; t++) {
        int op = rng() % 4;
        if (op == 0) cout << "set " << rng() % n << ' ' << val() << "\n";
        else if (op == 1) cout << "kth " << 1 + (long long)(rng() % (unsigned long long)(kind == 2 ? cap : (kind == 0 ? n + 2 : 3 * n + 3))) << "\n";
        else if (op == 2) cout << "first " << val() << ' ' << rng() % n << "\n";
        else cout << "minpos 0 0\n";
    }
}
