#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<array<long long, 2>> events;           // sweep: +1 at start, -1 at end; starts first when positions tie
    for (int i = 0; i < n; ++i) {
        long long s, e;
        scanf("%lld %lld", &s, &e);
        events.push_back({s, -1});
        events.push_back({e, +1});
    }
    sort(events.begin(), events.end());           // at the same position: -1 (start) sorts before +1 (end)
    int open = 0, blocks = 0;
    long long covered = 0, lastStart = 0;
    for (auto [x, kind] : events) {
        if (kind == -1) {
            if (open == 0) { ++blocks; lastStart = x; }
            ++open;
        } else {
            --open;
            if (open == 0) covered += x - lastStart;
        }
    }
    printf("%d %lld\n", blocks, covered);
}
