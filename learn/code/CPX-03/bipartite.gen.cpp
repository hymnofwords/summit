#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int L = R(1, 6), Rr = R(1, 6), m = R(0, 14);
    cout << L << " " << Rr << " " << m << "\n";
    for (int i = 0; i < m; ++i) cout << R(1, L) << " " << R(1, Rr) << "\n";
}
