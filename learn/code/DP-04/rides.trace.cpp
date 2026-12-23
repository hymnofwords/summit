#include <bits/stdc++.h>
using namespace std;
int main() {
    int w[4] = {4, 8, 6, 1};
    pair<int, int> dp[16]; dp[0] = {1, 0};
    printf("Weights 4, 8, 6, 1 and limit 10. A state is (rides, load of the open ride).\n\n| people in | best (rides, last load) | person added last |\n|:---|:---:|:---:|\n| none | (1, 0) | |\n");
    for (int m = 1; m < 16; ++m) {
        dp[m] = {99, 0}; int who = 0;
        for (int p = 0; p < 4; ++p) if (m >> p & 1) {
            auto t = dp[m ^ 1 << p];
            if (t.second + w[p] <= 10) t.second += w[p]; else t = {t.first + 1, w[p]};
            if (t < dp[m]) dp[m] = t, who = w[p];
        }
        string s; for (int p = 0; p < 4; ++p) if (m >> p & 1) s += (s.empty() ? "" : ", ") + to_string(w[p]);
        printf("| %s | (%d, %d) | %d |\n", s.c_str(), dp[m].first, dp[m].second, who);
    }
}
