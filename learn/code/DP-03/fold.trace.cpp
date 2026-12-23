#include <bits/stdc++.h>
using namespace std;
// Word GGCAAUCC, gap 2: table ties[l][r] and the traceback.
int main() {
    string s = "GGAAAUUCC";
    int n = s.size(), gap = 2;
    auto match = [](char x, char y) { return (x=='A'&&y=='U')||(x=='U'&&y=='A')||(x=='C'&&y=='G')||(x=='G'&&y=='C'); };
    vector<vector<int>> ties(n + 1, vector<int>(n + 1, 0));
    auto get = [&](int l, int r) { return l > r ? 0 : ties[l][r]; };
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            int best = get(l + 1, r);
            for (int k = l + gap + 1; k <= r; ++k)
                if (match(s[l], s[k])) best = max(best, 1 + get(l + 1, k - 1) + get(k + 1, r));
            ties[l][r] = best;
        }
    printf("Word GGAAAUUCC (positions 0 to 8), gap 2 (a tie needs j - i > 2). ties[l][r] = most ties inside letters l..r.\n\n| l \\ r |");
    for (int r = 0; r < n; ++r) printf(" %d (%c) |", r, s[r]);
    printf("\n|:---|");
    for (int r = 0; r < n; ++r) printf(":---:|");
    printf("\n");
    for (int l = 0; l < n; ++l) {
        printf("| %d (%c) |", l, s[l]);
        for (int r = 0; r < n; ++r) { if (r < l) printf("  |"); else printf(" %d |", get(l, r)); }
        printf("\n");
    }
    printf("\nThe most ties: %d. Walking back from (0, %d):\n\n", ties[0][n - 1], n - 1);
    function<void(int, int)> back = [&](int l, int r) {
        if (l >= r) return;
        if (ties[l][r] == get(l + 1, r)) { printf("- (%d, %d): letter %d stays free\n", l, r, l); back(l + 1, r); return; }
        for (int k = l + gap + 1; k <= r; ++k)
            if (match(s[l], s[k]) && ties[l][r] == 1 + get(l + 1, k - 1) + get(k + 1, r)) {
                printf("- (%d, %d): tie letter %d (%c) with letter %d (%c)\n", l, r, l, s[l], k, s[k]);
                back(l + 1, k - 1); back(k + 1, r); return;
            }
    };
    back(0, n - 1);
}
