#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n;
    for (;;) {
        n = R(0, 3) == 0 ? (R(0, 1) ? 257 : 12289) : R(2, 3000);
        bool p = true;
        for (int d = 2; d * d <= n; ++d) p &= n % d != 0;
        if (p) break;
    }
    cout << R(0, n - 1) << " " << n << "\n";
}
