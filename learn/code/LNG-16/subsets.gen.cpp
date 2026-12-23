#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(0, 12);
    cout << n << " " << R(0, 20) << "\n";
    for (int i = 0; i < n; ++i) cout << R(1, 8) << " ";
    cout << "\n";
}
