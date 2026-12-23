// Distinct quotients, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    scanf("%lld", &n);
    // [region snippet]
    long long s = (long long)sqrtl((long double)n);
    while (s * s > n) --s;
    while ((s + 1) * (s + 1) <= n) ++s;
    long long answer = n >= s * (s + 1) ? 2 * s : 2 * s - 1;
    // [endregion]
    printf("%lld\n", answer);
}
