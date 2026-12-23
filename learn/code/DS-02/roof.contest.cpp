#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<pair<int, ll>> events;
    while (m--) {
        int l, r;
        ll x;
        scanf("%d %d %lld", &l, &r, &x);
        events.push_back({l, x});
        events.push_back({r + 1, -x});
    }
    sort(events.begin(), events.end());
    ll run = 0, best = LLONG_MIN, total = 0;
    int where = 0;
    size_t e = 0;
    for (int i = 1; i <= n; ++i) {
        while (e < events.size() && events[e].first <= i) run += events[e++].second;
        total += run;
        if (run > best) { best = run; where = i; }
    }
    printf("%lld %d %lld\n", best, where, total);
}
