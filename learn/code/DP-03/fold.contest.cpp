// Thread folding, contest version: the same table, written by asking what happens to the LAST letter.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int gap;
    string s;
    cin >> gap >> s;
    int n = s.size();
    auto ok = [&](char x, char y) {
        return (x == 'A' && y == 'U') || (x == 'U' && y == 'A') || (x == 'C' && y == 'G') || (x == 'G' && y == 'C');
    };
    // [region snippet]
    vector<vector<int>> f(n + 2, vector<int>(n + 2, 0));       // f[l][r + 1] for letters l..r
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            int best = f[l][r];                                // last letter free
            for (int k = l; k + gap + 1 <= r; ++k)             // last letter tied to letter k
                if (ok(s[k], s[r])) best = max(best, f[l][k] + 1 + f[k + 1][r]);
            f[l][r + 1] = best;
        }
    // [endregion]
    printf("%d\n", f[0][n]);
}
