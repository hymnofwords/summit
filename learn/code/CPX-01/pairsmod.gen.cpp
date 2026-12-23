#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 12);
    long long k = R(1, 3) == 1 ? R(1, 1000000000) : R(1, 8);
    cout << n << " " << k << "\n";
    for (int i = 0; i < n; ++i) cout << (R(1, 3) == 1 ? R(1, 1000000000) : R(1, 30)) << (i + 1 < n ? " " : "\n");
}
