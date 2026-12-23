#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; scanf("%d", &t);
    while (t--) {
        long long n; scanf("%lld", &n);
        printf("%lld\n", 2 * n - __builtin_popcountll(n));   // n + n/2 + n/4 + ... = 2n - (number of one bits in n)
    }
}
