#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 6), extra = R(0, 4);
    cout << n << " " << n - 1 + extra << " " << R(0, n - 1) << "\n";
    for (int v = 1; v < n; ++v) cout << R(0, v - 1) << " " << v << "\n";
    while (extra--) { int a = R(0, n - 1), b = (a + R(1, n - 1)) % n; cout << a << " " << b << "\n"; }
}
