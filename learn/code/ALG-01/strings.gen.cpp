#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int k = R(1, 4), m = R(0, 8);
    cout << k << " " << m << " " << R(0, 8) << "\n";
    for (int i = 0; i < m; ++i) cout << char('a' + R(0, k - 1)) << char('a' + R(0, k - 1)) << "\n";
}
