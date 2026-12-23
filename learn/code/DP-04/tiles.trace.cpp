#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("A 2 by 3 floor, cells filled in reading order. A mask bit c means column c is already covered for the next visit (bits written column 2, 1, 0).\n\n| after deciding cell | states (mask: ways) |\n|:---:|:---|\n");
    vector<long long> dp(8, 0); dp[0] = 1;
    for (int r = 0; r < 2; ++r) for (int c = 0; c < 3; ++c) {
        vector<long long> nx(8, 0);
        for (int m = 0; m < 8; ++m) { if (!dp[m]) continue;
            if (m >> c & 1) { nx[m ^ 1 << c] += dp[m]; continue; }
            if (r + 1 < 2) nx[m | 1 << c] += dp[m];
            if (c + 1 < 3 && !(m >> (c + 1) & 1)) nx[m | 2 << c] += dp[m]; }
        dp.swap(nx);
        string s; for (int m = 0; m < 8; ++m) if (dp[m]) s += (s.empty() ? "" : ", ") + string() + char('0' + (m >> 2 & 1)) + char('0' + (m >> 1 & 1)) + char('0' + (m & 1)) + ": " + to_string(dp[m]);
        printf("| (%d, %d) | %s |\n", r, c, s.c_str());
    }
    printf("\nThe answer is the count in state 000 at the end: %lld.\n", dp[0]);
}
