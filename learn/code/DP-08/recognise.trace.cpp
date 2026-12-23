#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Heights 1, 3, 6 with c = 2. Each earlier position j is a line with slope -2h[j] and intercept dp[j] + h[j]^2.\n\n| i | h[i] | lines so far (m, b) | best m*h+b | dp[i] |\n|:---:|:---:|:---|:---:|:---:|\n");
    printf("| 0 | 1 | none | - | 0 |\n| 1 | 3 | (-2, 1) | -5 | 6 |\n| 2 | 6 | (-2, 1), (-6, 15) | -21 | 17 |\n");
}
