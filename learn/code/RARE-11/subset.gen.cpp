#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(0, 6), top = R(0, 1) ? 5 : MOD - 1;
    cout << n << "\n";
    for (int t = 0; t < 2; ++t) {
        for (int s = 0; s < (1 << n); ++s) cout << R(0, top) << " ";
        cout << "\n";
    }
}
