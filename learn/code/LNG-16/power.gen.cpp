#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int q = (int)R(1, 5);
    while (q--) cout << R(0, R(0, 1) ? 20 : 1000000000) << " " << R(0, 300) << " " << (R(0, 3) ? R(1, 1000000000) : 1) << "\n";
}
