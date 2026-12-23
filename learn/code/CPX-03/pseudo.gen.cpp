#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 14), top = R(0, 1) ? 10 : 2000;
    cout << n << "\n";
    for (int i = 0; i < n; ++i) cout << R(1, top) << " ";
    cout << "\n";
}
