#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
int n, k;
vector<u32> skill;
int best = -1;
long long ways = 0;
void go(int i, u32 have, int size) {
    if (i == n) {
        if (have == (1u << k) - 1 && size > 0) {
            if (best == -1 || size < best) { best = size; ways = 1; }
            else if (size == best) ++ways;
        }
        return;
    }
    go(i + 1, have, size);
    go(i + 1, have | skill[i], size + 1);
}
int main() {
    scanf("%d %d", &n, &k);
    skill.resize(n);
    for (u32& s : skill) scanf("%u", &s);
    if (k == 0) { printf("0 1\n"); return 0; }
    go(0, 0, 0);
    printf("%d %lld\n", best, ways);
}
