#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
ll S, cnt = 0;
vector<ll> a, suf;
void dfs(int i, ll need) {                           // need = what the remaining items must still add up to
    if (need == 0) {                                 // the rest are all skipped, or all zero: items are positive
        ++cnt;                                       // skipping everything left is the only way to add 0
        return;
    }
    if (i == n || need < 0 || suf[i] < need) return;
    dfs(i + 1, need - a[i]);
    dfs(i + 1, need);
}
int main() {
    scanf("%d %lld", &n, &S);
    a.resize(n);
    for (auto& x : a) scanf("%lld", &x);
    sort(a.rbegin(), a.rend());                      // big items first: the cut-offs bite earlier
    suf.assign(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) suf[i] = suf[i + 1] + a[i];
    dfs(0, S);
    printf("%lld\n", cnt);
}
