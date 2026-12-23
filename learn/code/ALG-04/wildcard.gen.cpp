#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 14), m = R(1, n);
    auto s = [&](int k) { string x; while (k--) x += R(0, 4) == 0 ? '?' : char('a' + R(0, 2)); return x; };
    cout << s(n) << " " << s(m) << "\n";
}
