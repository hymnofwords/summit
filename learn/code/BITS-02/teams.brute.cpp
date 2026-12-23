#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> quarrel, groupOf;
long long countAll(int person, int groups) {                 // restricted growth strings: person goes into an old group or a new one
    if (person == n) return 1;
    long long total = 0;
    for (int g = 0; g <= groups; ++g) {
        bool fine = true;
        for (int other = 0; other < person && fine; ++other)
            if (groupOf[other] == g && (quarrel[person] >> other & 1)) fine = false;
        if (!fine) continue;
        groupOf[person] = g;
        total += countAll(person + 1, max(groups, g + 1));
    }
    return total;
}
int main() {
    int m;
    scanf("%d %d", &n, &m);
    quarrel.assign(n, 0); groupOf.assign(n, 0);
    while (m--) { int u, v; scanf("%d %d", &u, &v); --u; --v; quarrel[u] |= 1 << v; quarrel[v] |= 1 << u; }
    printf("%lld\n", countAll(0, 0));
}
