#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    auto word = [&](int n, int k) { string s; for (int i = 0; i < n; ++i) s += (char)('a' + R(0, k - 1)); return s; };
    int n = R(1, 24), q = R(1, 8);
    cout << word(n, R(1, 3)) << "\n" << q << "\n";
    while (q--) cout << R(0, n - 1) << " " << R(0, n - 1) << "\n";
}
