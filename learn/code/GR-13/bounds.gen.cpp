#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 4), m = R(1, 6);
    cout << n << " " << m << "\n";
    while (m--) {
        int u = R(0, n - 1), v = R(0, n - 2);
        if (v >= u) ++v;
        int lo = R(0, 3) == 0 ? R(1, 2) : 0;
        cout << u << " " << v << " " << lo << " " << R(lo, 2) << "\n";
    }
}
