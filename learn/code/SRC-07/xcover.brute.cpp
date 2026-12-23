#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<int> sets;
long long go(int idx, int covered) {                    // decide the sets one by one: take it or leave it
    if (idx == m) return covered == (1 << n) - 1;
    long long total = go(idx + 1, covered);
    if (!(sets[idx] & covered)) total += go(idx + 1, covered | sets[idx]);
    return total;
}
int main() {
    scanf("%d %d", &n, &m);
    sets.assign(m, 0);
    for (int& s : sets) { int c; scanf("%d", &c); while (c--) { int x; scanf("%d", &x); s |= 1 << (x - 1); } }
    printf("%lld\n", go(0, 0));
}
