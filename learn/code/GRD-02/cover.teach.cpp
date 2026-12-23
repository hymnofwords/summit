// cover: a road from point 0 to point L and n closed intervals [l, r]. Choose as few intervals as possible so that every point of [0, L] lies in a chosen one.
// Print the number, or -1 if no choice covers the road.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
// Greedy "stays ahead": after k picks the covered road reaches as far as any k intervals can reach.
// Each round, look at every interval that starts at or before the current reach and keep the one that ends farthest.
int fewestToCover(int L, vector<pair<int, int>> iv) {          // pair = (l, r)
    sort(iv.begin(), iv.end());                              // by left end
    int n = (int)iv.size(), i = 0, picks = 0;
    long long reach = 0;                                     // everything in [0, reach] is covered (once picks > 0)
    while (true) {
        long long best = -1;
        while (i < n && iv[i].first <= reach) best = max<long long>(best, iv[i++].second);
        bool progress = picks == 0 ? best >= 0 : best > reach;   // the first pick must contain point 0, later ones must reach farther
        if (!progress) return -1;
        ++picks;
        reach = best;
        if (reach >= L) return picks;
    }
}
// [endregion]

int main() {
    int L, n;
    scanf("%d %d", &L, &n);
    vector<pair<int, int>> iv(n);
    for (auto& [l, r] : iv) scanf("%d %d", &l, &r);
    printf("%d\n", fewestToCover(L, iv));
}
