#include <bits/stdc++.h>
using namespace std;
// Boxes with shapes 10x30, 30x5, 5x60, 60x8 (p = 10 30 5 60 8).
int main() {
    vector<long long> p = {10, 30, 5, 60, 8};
    int n = 4;
    vector<vector<long long>> cost(n + 1, vector<long long>(n + 1, 0)), cut(n + 1, vector<long long>(n + 1, 0));
    printf("Boxes: 1 = 10x30, 2 = 30x5, 3 = 5x60, 4 = 60x8. cost[l][r] = least cost of multiplying boxes l..r.\n\n");
    printf("| boxes | split after | left cost + right cost + product | total |\n|:---:|:---:|:---|:---:|\n");
    for (int len = 2; len <= n; ++len)
        for (int l = 1; l + len - 1 <= n; ++l) {
            int r = l + len - 1;
            long long best = LLONG_MAX;
            int arg = 0;
            for (int k = l; k < r; ++k) {
                long long join = p[l - 1] * p[k] * p[r], v = cost[l][k] + cost[k + 1][r] + join;
                printf("| %d..%d | %d | %lld + %lld + (%lld x %lld x %lld = %lld) | %lld |\n", l, r, k, cost[l][k], cost[k + 1][r], p[l - 1], p[k], p[r], join, v);
                if (v < best) best = v, arg = k;
            }
            cost[l][r] = best; cut[l][r] = arg;
        }
    printf("\nThe best total for boxes 1..4 is %lld. Reading the best splits back:\n\n", cost[1][n]);
    function<string(int, int)> brackets = [&](int l, int r) -> string {
        if (l == r) return to_string(l);
        int k = cut[l][r];
        return "(" + brackets(l, k) + " " + brackets(k + 1, r) + ")";
    };
    printf("Bracketing: %s\n", brackets(1, n).c_str());
}
