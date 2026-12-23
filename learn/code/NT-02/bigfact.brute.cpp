#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll x;
        scanf("%lld", &x);
        ll largest = 1;
        int distinct = 0;
        for (ll d = 2; d * d <= x; ++d)
            if (x % d == 0) { ++distinct; largest = d; while (x % d == 0) x /= d; }
        if (x > 1) { ++distinct; largest = x; }
        printf("%lld %d\n", largest, distinct);
    }
}
