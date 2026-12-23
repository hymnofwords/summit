// Doors in a corridor, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    scanf("%lld", &n);
    // [region snippet]
    long long s = (long long)sqrtl((long double)n);
    while (s * s > n) --s;
    while ((s + 1) * (s + 1) <= n) ++s;
    // [endregion]
    printf("%lld\n", s);
}
