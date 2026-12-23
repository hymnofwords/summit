#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 7), m = R(0, 11), k = R(0, 3), top = R(1, 12);
    cout << n << " " << m << " " << k << "\n";
    for (int i = 0; i < m; ++i) cout << R(1, n) << " " << R(1, n) << " " << R(1, top) << "\n";
}
