#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 12);
    cout << n << "\n";
    for (int i = 1; i < n; ++i) cout << R(0, R(0, 1) ? i - 1 : 0) << " ";
    cout << "\n";
}
