// Best load of up to twenty items, contest version: depth-first search with no tables.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n;
ll W, w[20], v[20], best = 0;

// [region snippet]
void dfs(int i, ll weight, ll value) {
    if (weight > W) return;                          // too heavy: no later item can make it lighter
    if (i == n) { best = max(best, value); return; }
    dfs(i + 1, weight + w[i], value + v[i]);         // take item i
    dfs(i + 1, weight, value);                       // leave item i
}
// [endregion]

int main() {
    scanf("%d %lld", &n, &W);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &w[i], &v[i]);
    dfs(0, 0, 0);
    printf("%lld\n", best);
}
