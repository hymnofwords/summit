// ranges: n closed ranges [s, e] on a line (s <= e). Ranges that share at least one point belong to the same block.
// Print the number of blocks and the total length covered.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<pair<long long, long long>> r(n);
    for (auto& p : r) scanf("%lld %lld", &p.first, &p.second);
    sort(r.begin(), r.end());
    int blocks = 0;
    long long covered = 0, curStart = 0, curEnd = 0;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && r[i].first <= curEnd) curEnd = max(curEnd, r[i].second);
        else {
            if (i > 0) covered += curEnd - curStart;
            curStart = r[i].first;
            curEnd = r[i].second;
            ++blocks;
        }
    }
    covered += curEnd - curStart;
    printf("%d %lld\n", blocks, covered);
}
