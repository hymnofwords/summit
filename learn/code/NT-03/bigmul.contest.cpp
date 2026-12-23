// Product modulo a big number, contest version: the 128-bit type.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        unsigned long long a, b, m;
        scanf("%llu %llu %llu", &a, &b, &m);
        // [region snippet]
        unsigned long long result = (unsigned long long)((unsigned __int128)a * b % m);
        // [endregion]
        printf("%llu\n", result);
    }
}
