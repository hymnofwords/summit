#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 7), m = R(1, 12), pairs = R(1, 3);
    cout << n << " " << m << " " << pairs << "\n";
    for (int i = 0; i < m; ++i) cout << (i + 1 < n && R(0, 3) ? i : R(0, n - 1)) << " " << (i + 1 < n ? i + 1 : R(0, n - 1)) << " " << R(0, 20) << "\n";
    for (int i = 0; i < pairs; ++i) cout << R(0, n - 1) << " " << R(0, n - 1) << "\n";
}
