#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int t = (int)R(1, 6);
    cout << t << "\n";
    for (int i = 0; i < t; ++i) cout << (R(1, 4) == 1 ? R(1, 3000) : R(1, 40)) << "\n";
}
