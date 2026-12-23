#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 13), top = R(0, 1) ? 9 : 1000000000;
    cout << n << "\n";
    for (int i = 0; i < n; ++i) cout << R(0, top) << " ";
    cout << "\n";
    bool chain = R(0, 3) == 0;
    for (int i = 2; i <= n; ++i) cout << (chain ? i - 1 : R(1, i - 1)) << " " << i << "\n";
}
