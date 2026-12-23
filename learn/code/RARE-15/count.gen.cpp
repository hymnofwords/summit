#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 7), extra = R(0, 7), top = R(1, 3);
    cout << n << " " << n - 1 + extra << "\n";
    for (int v = 1; v < n; ++v) cout << R(0, v - 1) << " " << v << " " << R(1, top) << "\n";
    while (extra--) cout << R(0, n - 1) << " " << R(0, n - 1) << " " << R(1, top) << "\n";
}
