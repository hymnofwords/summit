#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto big = [&](int d) { long long hi = 1; for (int k = rng() % (d + 1); k > 0; k--) hi *= 10; return (long long)(rng() % hi) + 1; };
    int t = rng() % 8 + 1;
    cout << t << "\n";
    while (t--) {
        long long n = big(9), p = big(9), k = n * p;
        int kind = rng() % 4;
        if (kind == 0) k = max(1LL, k - 1);
        if (kind == 1) k++;
        if (kind == 2) { n = big(18); p = big(18); k = big(18); }
        cout << n << " " << p << " " << min(k, 1'000'000'000'000'000'000LL) << "\n";
    }
}
