#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Values 2, 2, 3 with c = 5: the prefix sums are the query points.\n\n| i | prefix P | best over j of (dp[j] + (P - P[j])^2) + 5 |\n|:---:|:---:|:---:|\n");
    int p[4] = {0, 2, 4, 7}, d[4] = {0};
    for (int i = 1; i < 4; ++i) { d[i] = INT_MAX; for (int j = 0; j < i; ++j) d[i] = min(d[i], d[j] + (p[i] - p[j]) * (p[i] - p[j]) + 5); printf("| %d | %d | %d |\n", i, p[i], d[i]); }
}
