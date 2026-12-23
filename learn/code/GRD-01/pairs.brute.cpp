#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    sort(a.begin(), a.end());
    long long best = LLONG_MAX;
    do {                                       // every arrangement; consecutive entries form the pairs
        long long worst = 0;
        for (int i = 0; i < n; i += 2) worst = max(worst, a[i] + a[i + 1]);
        best = min(best, worst);
    } while (next_permutation(a.begin(), a.end()));
    printf("%lld\n", best);
}
