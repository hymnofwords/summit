#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<u32> skill(n);
    for (u32& s : skill) scanf("%u", &s);
    u32 full = (1u << k) - 1;
    int best = -1;
    long long ways = 0;
    for (u32 mask = (full == 0 ? 0 : 1); mask < (1u << n); ++mask) {
        u32 have = 0;
        for (int i = 0; i < n; ++i)
            if ((mask >> i) & 1) have |= skill[i];
        if (have == full) {
            int sz = __builtin_popcount(mask);
            if (best == -1 || sz < best) { best = sz; ways = 1; }
            else if (sz == best) ++ways;
        }
    }
    if (full == 0) { best = 0; ways = 1; }
    printf("%d %lld\n", best, ways);
}
