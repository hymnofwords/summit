#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int q = (int)R(1, 6);
    while (q--) cout << (R(0, 1) ? R(0, 100) : R(0, 1000000000000000000LL)) << "\n";
}
