// unpaired: n numbers (n even + 2). Every value occurs exactly twice except two different values that occur once.
// Print the two values, smaller first.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int n;
    scanf("%d", &n);
    vector<ull> a(n);
    ull all = 0;
    for (ull& x : a) { scanf("%llu", &x); all ^= x; }
    ull bit = all & (0 - all);
    ull u = 0, v = 0;
    for (ull x : a) (x & bit ? u : v) ^= x;
    printf("%llu %llu\n", min(u, v), max(u, v));
}
