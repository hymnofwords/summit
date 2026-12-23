#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8), top = R(0, 1) ? 9 : 1000000000;
    cout << n << "\n";
    for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) cout << (i == j ? 0 : R(1, top)) << (j + 1 < n ? " " : "\n");
}
