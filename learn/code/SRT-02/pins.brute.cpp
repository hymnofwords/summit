#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> l(n), r(n);
    vector<int> cand;
    for (int i = 0; i < n; ++i) { scanf("%d %d", &l[i], &r[i]); cand.push_back(l[i]); cand.push_back(r[i]); }
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());
    int m = (int)cand.size(), best = n;
    for (int mask = 0; mask < (1 << m); ++mask) {              // every subset of the end points
        bool ok = true;
        for (int i = 0; i < n && ok; ++i) {
            bool stabbed = false;
            for (int j = 0; j < m; ++j) if ((mask >> j & 1) && l[i] <= cand[j] && cand[j] <= r[i]) stabbed = true;
            ok = stabbed;
        }
        if (ok) best = min(best, __builtin_popcount(mask));
    }
    printf("%d\n", best);
}
