#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 12);
    long long hi = R(1, 3) == 1 ? 1000000000LL : R(1, 25);
    long long d = R(1, 4) == 1 ? R(0, 2000000000LL) : R(0, 12);
    cout << n << " " << d << "\n";
    for (int i = 0; i < n; ++i) cout << R(-hi, hi) << (i + 1 < n ? " " : "\n");
}
