#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int a[4] = {4, 2, 3, 5}, p[5] = {0};
    for (int i = 0; i < 4; ++i) p[i + 1] = p[i] + a[i];
    int dp[4][4] = {0}, opt[4][4] = {0};
    for (int i = 0; i < 4; ++i) opt[i][i] = i;
    printf("Piles 4 2 3 5. Positions are counted from 0.\n\n| interval | split range tried | best split | cost |\n|:---:|:---:|:---:|:---:|\n");
    for (int len = 2; len <= 4; ++len)
        for (int i = 0, j = len - 1; j < 4; ++i, ++j) {
            int lo = opt[i][j - 1], hi = min(j - 1, opt[i + 1][j]); dp[i][j] = INT_MAX;
            for (int k = lo; k <= hi; ++k) if (dp[i][k] + dp[k + 1][j] < dp[i][j]) dp[i][j] = dp[i][k] + dp[k + 1][j], opt[i][j] = k;
            dp[i][j] += p[j + 1] - p[i];
            printf("| %d to %d | %d to %d | %d | %d |\n", i, j, lo, hi, opt[i][j], dp[i][j]);
        }
}
