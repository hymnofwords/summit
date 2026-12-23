#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, lo, hi;
    scanf("%d %d %d", &n, &lo, &hi);
    // [region snippet]
    vector<int> a(n);
    for (auto& x : a) { scanf("%d", &x); x = min(max(x, lo), hi); }
    long long sum = accumulate(a.begin(), a.end(), 0LL);
    sort(a.begin(), a.end());
    size_t distinct = unique(a.begin(), a.end()) - a.begin();
    printf("%lld\n%zu\n", sum, distinct);
    // [endregion]
}
