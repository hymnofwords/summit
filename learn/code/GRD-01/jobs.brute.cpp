#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> t(n), w(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &t[i], &w[i]);
    vector<int> p(n), bestOrder;
    iota(p.begin(), p.end(), 0);
    long long best = LLONG_MAX;
    do {                                                       // permutations come in lexicographic order
        long long clock = 0, cost = 0;
        for (int i : p) { clock += t[i]; cost += w[i] * clock; }
        if (cost < best) { best = cost; bestOrder = p; }       // strict: keeps the lexicographically first best
    } while (next_permutation(p.begin(), p.end()));
    printf("%lld\n", best);
    for (int k = 0; k < n; ++k) printf("%d%c", bestOrder[k] + 1, k + 1 < n ? ' ' : '\n');
}
