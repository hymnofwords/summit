#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    auto W = [&](int lo, int hi, int k) { string s; int n = R(lo, hi); while (n--) s += char('a' + R(0, k - 1)); return s; };
    cout << W(1, 9, R(1, 3)) << " " << R(1, 50) << "\n";
}
