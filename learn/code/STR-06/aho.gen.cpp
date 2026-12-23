#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    auto word = [&](int n, int k) { string s; for (int i = 0; i < n; ++i) s += (char)('a' + R(0, k - 1)); return s; };
    int n = R(1, 8), k = R(1, 3), m = R(1, 4);
    cout << n << " " << k << " " << m << "\n";
    while (m--) cout << word(R(1, 4), k) << "\n";
}
