#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 6);
    long long hi = R(0, 1) ? 40 : 1200;
    cout << n << "\n";
    while (n--) cout << R(0, hi) << " ";
    cout << "\n";
}
