#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    auto W = [&](int lo, int hi, int k) { string s; int n = R(lo, hi); while (n--) s += char('a' + R(0, k - 1)); return s; };
    int k = R(1, 2), m = R(1, 7);
    while (m--) { int x = R(0, 5); if (x == 0) cout << '*'; else if (x == 1) cout << '?'; else cout << char('a' + R(0, k - 1)); }
    cout << " " << W(1, 10, k) << "\n";
}
