#include <bits/stdc++.h>
using namespace std;
// [region solve]
struct Jumps {
    static const int B = 60;
    vector<array<int, B>> up;                      // up[x][j] = where x is after 2^j steps
    Jumps(const vector<int>& f) : up(f.size()) {
        for (size_t x = 0; x < f.size(); ++x) up[x][0] = f[x];
        for (int j = 1; j < B; ++j)
            for (size_t x = 0; x < f.size(); ++x) up[x][j] = up[up[x][j - 1]][j - 1];
    }
    int after(int x, long long k) const {
        for (int j = 0; j < B; ++j)
            if (k >> j & 1) x = up[x][j];
        return x;
    }
};
// [endregion]
int main() {
    int n, q;
    cin >> n;
    vector<int> f(n + 1, 0);
    for (int i = 1; i <= n; ++i) cin >> f[i];
    Jumps jumps(f);
    cin >> q;
    while (q--) { int x; long long k; cin >> x >> k; cout << jumps.after(x, k) << "\n"; }
}
