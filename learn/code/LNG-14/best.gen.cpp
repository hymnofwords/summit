#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 12);
    long long lim = R(0, 1) ? 3 : 2147483647;
    cout << n << "\n";
    for (int i = 0; i < n; ++i) cout << R(-lim, lim) << " \n"[i + 1 == n];
}
