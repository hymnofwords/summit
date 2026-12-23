#include <bits/stdc++.h>
using namespace std;
int n;
vector<long long> p;
long long go(int left) {                                    // try every first piece, no table
    if (left == 0) return 0;
    long long best = 0;
    for (int first = 1; first <= left; ++first) best = max(best, p[first] + go(left - first));
    return best;
}
int main() {
    scanf("%d", &n);
    p.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%lld", &p[i]);
    printf("%lld\n", go(n));
}
