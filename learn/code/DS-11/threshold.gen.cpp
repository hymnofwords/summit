#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 30), c = R(1, 8), q = R(1, 15);
    cout << n << " " << c << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << (R(0, 1) ? 1 : R(1, c)) << " ";
    cout << "\n";
    for (int i = 0; i < q; ++i) cout << R(1, c) << " " << R(1, c) << "\n";
}
