#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    // [region snippet]
    map<pair<int, int>, ll> t;
    while (n--) {
        int a, b, w;
        scanf("%d %d %d", &a, &b, &w);
        t[{a, b}] += w;
    }
    while (m--) {
        int a, b;
        scanf("%d %d", &a, &b);
        auto it = t.lower_bound({a, b});
        if (it == t.end()) puts("none");
        else printf("%d %d %lld\n", it->first.first, it->first.second, it->second);
    }
    // [endregion]
}
