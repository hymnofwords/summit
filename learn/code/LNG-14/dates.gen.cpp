#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int hi = R(0, 1) ? 2 : 12;
    for (int i = 0; i < 2; ++i) cout << R(1, hi == 2 ? 2 : 28) << " " << R(1, hi) << " " << R(2024, 2026) << "\n";
}
