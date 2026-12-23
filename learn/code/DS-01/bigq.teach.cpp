// bigq: n values up to 10^18, then q queries. For each query print how many times that value appears.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    map<ll, int> cnt;
    for (int i = 0; i < n; ++i) { ll v; scanf("%lld", &v); ++cnt[v]; }
    while (q--) {
        ll v;
        scanf("%lld", &v);
        auto it = cnt.find(v);                    // find does not add the missing key
        printf("%d\n", it == cnt.end() ? 0 : it->second);
    }
}
