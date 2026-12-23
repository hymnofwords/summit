#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> P(n + 1, 0);
    for (int i = 1; i <= n; ++i) { ll m; scanf("%lld", &m); P[i] = P[i - 1] + m; }
    int first = -1;
    for (int i = 1; i <= n && first == -1; ++i)
        if (P[i] < 0) first = i;
    printf("%d %lld %d\n", first, *min_element(P.begin() + 1, P.end()), (int)count(P.begin() + 1, P.end(), 0LL));
}
