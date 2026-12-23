#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 9);
    long long hi = R(0, 2) == 0 ? 3 : (R(0, 1) ? 20 : 1000000000);
    cout << n << "\n";
    for (int i = 0; i < n; ++i) cout << R(1, hi) << (i + 1 < n ? " " : "\n");
}
