#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int l = R(1, 7), r = R(1, 7), m = R(0, 18);
    cout << l << " " << r << " " << m << "\n";
    for (int i = 0; i < m; ++i) cout << R(1, l) << " " << R(1, r) << "\n";
}
