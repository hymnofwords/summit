#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937 rng(argc > 1 ? (unsigned)stoul(argv[1]) : 42u);
    auto R = [&](int a, int b) { return uniform_int_distribution<int>(a, b)(rng); };
    int n = R(1, 12), q = R(1, 6), lim = R(0, 1) ? 10 : 1000000000;
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << R(-lim, lim) << " \n"[i + 1 == n];
    while (q--) { int l = R(0, n), r = R(l, n); cout << l << " " << r << "\n"; }
}
