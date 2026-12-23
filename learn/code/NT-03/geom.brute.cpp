#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ull x, n, m;
        scanf("%llu %llu %llu", &x, &n, &m);
        unsigned __int128 term = 1 % m, sum = 0;           // term = x^i mod m, added one by one
        for (ull i = 0; i < n; ++i) {
            sum = (sum + term) % m;
            term = term * (x % m) % m;
        }
        printf("%llu\n", (ull)sum);
    }
}
