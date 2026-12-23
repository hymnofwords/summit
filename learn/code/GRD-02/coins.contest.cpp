#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> c(n);
    for (int& x : c) scanf("%d", &x);
    // [region snippet]
    // Same idea with a wider range: check every amount below twice the largest coin.
    int limit = 2 * c.back();
    vector<int> best(limit + 1, 1 << 30);
    best[0] = 0;
    for (int x = 1; x <= limit; ++x)
        for (int coin : c)
            if (coin <= x) best[x] = min(best[x], best[x - coin] + 1);
    int answer = -1;
    for (int x = 1; x <= limit && answer < 0; ++x) {
        int greedy = 0;
        for (int rest = x, j = n - 1; j >= 0; --j) { greedy += rest / c[j]; rest %= c[j]; }
        if (greedy > best[x]) answer = x;
    }
    printf("%d\n", answer);
    // [endregion]
}
