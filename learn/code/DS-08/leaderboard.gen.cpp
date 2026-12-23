#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = 1 + rng() % 20;
    bool big = rng() % 2;
    auto val = [&]() -> long long { return big ? (long long)(rng() % 2000000001ULL) - 1000000000LL : (long long)(rng() % 6); };
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << val() << (i + 1 < n ? ' ' : '\n');
    int q = 1 + rng() % 40;
    cout << q << "\n";
    for (int t = 0; t < q; t++) {
        int kind = rng() % 3;
        if (kind == 0) cout << "set " << rng() % n << ' ' << val() << "\n";
        else if (kind == 1) cout << "above " << (big ? val() : (long long)(rng() % 8) - 1) << "\n";
        else cout << "top " << 1 + rng() % n << "\n";
    }
}
