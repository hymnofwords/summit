#include <bits/stdc++.h>
using namespace std;
int main() {
    int c[3][3] = {{4, 2, 8}, {4, 3, 7}, {3, 1, 6}};
    int dp[8]; dp[0] = 0;
    printf("Costs: worker A 4 2 8, worker B 4 3 7, worker C 3 1 6 for jobs 1, 2, 3.\n\n| mask (jobs 3 2 1) | jobs given | workers used | best cost | last step |\n|:---:|:---|:---:|:---:|:---|\n| 000 | none | 0 | 0 | |\n");
    for (int m = 1; m < 8; ++m) {
        int w = __builtin_popcount(m) - 1, best = 1000, bj = 0;
        for (int j = 0; j < 3; ++j) if (m >> j & 1 && dp[m ^ 1 << j] + c[w][j] < best) best = dp[m ^ 1 << j] + c[w][j], bj = j;
        dp[m] = best;
        string bits, list;
        for (int j = 2; j >= 0; --j) bits += (m >> j & 1) ? '1' : '0';
        for (int j = 0; j < 3; ++j) if (m >> j & 1) list += (list.empty() ? "" : ", ") + to_string(j + 1);
        printf("| %s | %s | %d | %d | worker %c takes job %d |\n", bits.c_str(), list.c_str(), w + 1, best, 'A' + w, bj + 1);
    }
}
