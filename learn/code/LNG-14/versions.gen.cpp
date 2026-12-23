#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    for (int i = 0; i < 2; ++i) {
        int k = (int)R(1, 4);
        while (k--) cout << (R(0, 2) ? R(0, 2) : R(0, 120)) << (k ? "." : "\n");
    }
}
