// ledger: n records "a b w" (a, b are labels, w a signed amount). The total of every distinct pair (a, b) is kept.
// Then m queries "a b": print the smallest pair (a', b') that is >= (a, b) in the usual order, with its total,
// or "none" if there is no such pair.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
struct Cell {
    int a, b;
    bool operator<(const Cell& o) const {          // the order the map will use: by a, then by b
        if (a != o.a) return a < o.a;
        return b < o.b;
    }
};

map<Cell, ll> totals;

void record(int a, int b, int w) { totals[{a, b}] += w; }     // a missing key starts at 0

bool firstAtLeast(int a, int b, Cell& key, ll& sum) {
    auto it = totals.lower_bound({a, b});                     // smallest key not smaller than (a, b)
    if (it == totals.end()) return false;
    key = it->first;
    sum = it->second;
    return true;
}
// [endregion]

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n; ++i) {
        int a, b, w;
        scanf("%d %d %d", &a, &b, &w);
        record(a, b, w);
    }
    while (m--) {
        int a, b;
        scanf("%d %d", &a, &b);
        Cell c;
        ll s;
        if (firstAtLeast(a, b, c, s)) printf("%d %d %lld\n", c.a, c.b, s);
        else puts("none");
    }
}
