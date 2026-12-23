#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 5), m = R(1, 7);
    cout << n << " " << m << " 0 " << n - 1 << "\n";
    while (m--) {
        int u = R(0, n - 1), v = R(0, n - 2);
        if (v >= u) ++v;
        if (u > v) swap(u, v);                  // forward edges only, so no negative cycles
        cout << u << " " << v << " " << R(1, 2) << " " << R(0, 6) << "\n";
    }
}
