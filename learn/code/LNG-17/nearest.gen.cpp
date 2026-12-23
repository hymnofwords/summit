#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 8), q = (int)R(1, 8), hi = (int)R(1, 12);
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << R(0, hi) << (i + 1 < n ? " " : "\n");
    for (int i = 0; i < q; ++i) cout << R(0, hi + 2) << "\n";
}
