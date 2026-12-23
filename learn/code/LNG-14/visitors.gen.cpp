#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 12), hi = R(0, 1) ? 8 : 1000000000;
    cout << n << "\n";
    while (n--) { long long a = R(0, hi - 1); cout << a << " " << R(a + 1, hi) << "\n"; }
}
