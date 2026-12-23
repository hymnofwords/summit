#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937 rng(argc > 1 ? (unsigned)stoul(argv[1]) : 42u);
    auto R = [&](int a, int b) { return uniform_int_distribution<int>(a, b)(rng); };
    int t = R(1, 6), hi = R(0, 1) ? 5 : 1000000;
    cout << t << "\n";
    while (t--) {
        int n = R(1, 10);
        cout << n << "\n";
        for (int i = 0; i < n; ++i) cout << (R(0, 5) ? R(0, hi) : 1000000) << " \n"[i + 1 == n];
    }
}
