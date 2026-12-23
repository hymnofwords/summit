#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 70);
    cout << n << "\n";
    for (int i = 0; i < 2 * n; ++i) cout << R(-1000000000, 1000000000) % (R(0, 1) ? 1000000000 : 100) << " ";
    cout << "\n";
}
