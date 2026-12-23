#include <bits/stdc++.h>
using namespace std;
// Tray game on cards 3 9 1 2 7: lead[l][r] by length, with the best move.
int main() {
    vector<long long> a = {3, 9, 1, 2, 7};
    int n = a.size();
    vector<vector<long long>> lead(n, vector<long long>(n, 0));
    auto after = [&](int l, int r) -> long long { return l > r ? 0 : lead[l][r]; };
    printf("Cards: 3 9 1 2 7 (positions 0 to 4). lead[l][r] = the mover's best (own total - other's total) on cards l..r.\n\n");
    printf("| length | cards | take left 1 | take right 1 | take left 2 | take right 2 | lead |\n|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    for (int len = 1; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            long long o[4]; bool has[4] = {true, true, len >= 2, len >= 2};
            o[0] = a[l] - after(l + 1, r);
            o[1] = a[r] - after(l, r - 1);
            if (len >= 2) { o[2] = a[l] + a[l + 1] - after(l + 2, r); o[3] = a[r] + a[r - 1] - after(l, r - 2); }
            long long best = LLONG_MIN;
            for (int i = 0; i < 4; ++i) if (has[i]) best = max(best, o[i]);
            lead[l][r] = best;
            string cards;
            for (int i = l; i <= r; ++i) cards += to_string(a[i]) + (i < r ? " " : "");
            printf("| %d | %s |", len, cards.c_str());
            for (int i = 0; i < 4; ++i) { if (has[i]) printf(" %lld |", o[i]); else printf(" - |"); }
            printf(" **%lld** |\n", best);
        }
    long long total = 0;
    for (long long x : a) total += x;
    long long d = lead[0][n - 1];
    printf("\nThe lead of the first player is %lld. The cards sum to %lld, so the first player ends with %lld and the second with %lld.\n", d, total, (total + d) / 2, (total - d) / 2);
}
