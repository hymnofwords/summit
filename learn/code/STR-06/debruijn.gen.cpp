#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    auto word = [&](int n, int k) { string s; for (int i = 0; i < n; ++i) s += (char)('a' + R(0, k - 1)); return s; };
    (void)word;
    int k = R(1, 4), n = k == 1 ? R(1, 6) : k == 2 ? R(1, 4) : R(1, 2);
    cout << k << " " << n << "\n";
}
