#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int q = (int)R(1, 5);
    while (q--) { long long lim = R(0, 1) ? 30 : 3000; cout << R(0, lim) << " " << R(0, lim) << "\n"; }
}
