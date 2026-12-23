#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 10);
    long long lim = R(0, 1) ? 5 : 1000000000;
    cout << n << "\n";
    while (n--) { long long b = R(1, lim); cout << R(-lim, lim) << " " << (R(0, 1) ? b : -b) << "\n"; }
}
