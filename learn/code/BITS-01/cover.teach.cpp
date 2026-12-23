// cover: n people (n <= 20) and k skills (k <= 20). Person i has the skills given by the mask s_i (bit j = skill j).
// Print the size of the smallest team that has all k skills (or -1) and how many different teams of that size exist.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<u32> skill(n);
    for (u32& s : skill) scanf("%u", &s);
    u32 full = (1u << k) - 1;
    vector<u32> have(1u << n, 0);
    int best = -1;
    long long ways = 0;
    for (u32 mask = 1; mask < (1u << n); ++mask) {
        have[mask] = have[mask & (mask - 1)] | skill[__builtin_ctz(mask)];
        if (have[mask] == full) {
            int sz = __builtin_popcount(mask);
            if (best == -1 || sz < best) { best = sz; ways = 1; }
            else if (sz == best) ++ways;
        }
    }
    if (full == 0) { best = 0; ways = 1; }
    printf("%d %lld\n", best, ways);
}
