#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
ull add(ull x, ull y, ull m) { return x >= m - y ? x - (m - y) : x + y; }
// a * d mod m for a digit d <= 9: d additions.
ull times(ull a, int d, ull m) { ull r = 0; for (int i = 0; i < d; ++i) r = add(r, a, m); return r; }
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ull a, b, m;
        scanf("%llu %llu %llu", &a, &b, &m);
        a %= m;
        string s = to_string(b);                          // decimal long multiplication: r = r * 10 + digit * a
        ull r = 0;
        for (char ch : s) {
            ull t = 0;
            for (int i = 0; i < 10; ++i) t = add(t, r, m);   // r * 10
            r = add(t, times(a, ch - '0', m), m);
        }
        printf("%llu\n", r);
    }
}
