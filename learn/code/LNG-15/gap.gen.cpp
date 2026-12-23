#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    long long lim = R(0, 1) ? 60 : 1000000000;
    int n = (int)R(2, 10);
    cout << n << "\n";
    while (n--) cout << R(-lim, lim) << " ";
    cout << "\n";
}
