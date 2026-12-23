#include <bits/stdc++.h>
using namespace std;
// Ring of piles 8 1 1 2 6. Doubled row, cost of every window of 5, answer = min, and the merge order for the best start.
int main() {
    vector<long long> a = {8, 1, 1, 2, 6};
    int n = a.size();
    vector<long long> pre(2 * n + 1, 0);
    for (int i = 0; i < 2 * n; ++i) pre[i + 1] = pre[i] + a[i % n];
    vector<vector<long long>> cost(2 * n, vector<long long>(2 * n, 0));
    vector<vector<int>> cut(2 * n, vector<int>(2 * n, 0));
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len <= 2 * n; ++l) {
            int r = l + len - 1;
            long long best = LLONG_MAX;
            for (int k = l; k < r; ++k)
                if (cost[l][k] + cost[k + 1][r] < best) best = cost[l][k] + cost[k + 1][r], cut[l][r] = k;
            cost[l][r] = best + pre[r + 1] - pre[l];
        }
    printf("Ring of piles 8 1 1 2 6 (the last pile is next to the first). The doubled row is 8 1 1 2 6 8 1 1 2 6 (positions 0 to 9).\n\n");
    printf("Every way to cut the ring open is a window of 5 piles in the doubled row:\n\n| start | window | least merge cost |\n|:---:|:---:|:---:|\n");
    long long ans = LLONG_MAX; int bs = 0;
    for (int s = 0; s < n; ++s) {
        string piles;
        for (int i = s; i < s + n; ++i) piles += to_string(a[i % n]) + (i + 1 < s + n ? " " : "");
        printf("| %d | %s | %lld |\n", s, piles.c_str(), cost[s][s + n - 1]);
        if (cost[s][s + n - 1] < ans) ans = cost[s][s + n - 1], bs = s;
    }
    printf("\nThe best start is %d, with cost %lld. The merges, from the stored choices (each line: the two parts that join, and the cost of that join):\n\n", bs, ans);
    function<void(int, int, int)> walk = [&](int l, int r, int d) {
        if (l == r) return;
        int k = cut[l][r];
        printf("- %sjoin piles %d..%d (sum %lld) with piles %d..%d (sum %lld): cost %lld\n", string(2 * d, ' ').c_str(), l, k, pre[k + 1] - pre[l], k + 1, r, pre[r + 1] - pre[k + 1], pre[r + 1] - pre[l]);
        walk(l, k, d + 1);
        walk(k + 1, r, d + 1);
    };
    walk(bs, bs + n - 1, 0);
}
