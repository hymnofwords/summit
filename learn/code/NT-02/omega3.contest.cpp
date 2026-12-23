// Numbers with exactly three different prime factors, contest version: every prime adds one to its multiples.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<unsigned char> omega(n + 1, 0);
    for (int p = 2; p <= n; ++p)
        if (omega[p] == 0)                               // nobody has marked p, so p is prime
            for (int m = p; m <= n; m += p) ++omega[m];
    long long count = 0;
    for (int k = 2; k <= n; ++k) count += omega[k] == 3;
    // [endregion]
    printf("%lld\n", count);
}
