#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    auto word = [&](int n, int k) { string s; for (int i = 0; i < n; ++i) s += (char)('a' + R(0, k - 1)); return s; };
    int k = R(1, 3);
    auto wild = [&](int n) { string s = word(n, k); for (char& c : s) if (R(0, 4) == 0) c = '?'; return s; };
    cout << wild(R(1, 24)) << "\n" << wild(R(1, 5)) << "\n";
}
