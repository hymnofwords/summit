#include <bits/stdc++.h>
using namespace std;
long long a[20], n, S, cnt;
void go(int i, long long sum, bool any) {
    if (i == n) { if (any && sum == S) ++cnt; return; }
    go(i + 1, sum, any);
    go(i + 1, sum + a[i], true);
}
int main() {
    scanf("%lld %lld", &n, &S);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    go(0, 0, false);
    printf("%lld\n", cnt);
}
