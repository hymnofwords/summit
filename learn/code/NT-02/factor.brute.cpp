#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        long long x;
        scanf("%lld", &x);
        bool first = true;
        for (long long d = 2; d <= x; ++d) {
            int e = 0;
            while (x % d == 0) x /= d, ++e;
            if (e) { printf(first ? "%lld %d" : " %lld %d", d, e); first = false; }
        }
        printf("\n");
    }
}
