#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    long long best = LLONG_MIN, x;
    for (int i = 0; i < n; ++i) { scanf("%lld", &x); best = max(best, x); }
    printf("%lld\n", best);
}
