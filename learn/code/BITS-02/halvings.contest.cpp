// Halving game, contest version: count the zeros with the <bit> header.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    long long total = 0, best = 1;
    for (int i = 0; i < n; ++i) {
        unsigned long long a;
        scanf("%llu", &a);
        // [region snippet]
        int zeros = std::countr_zero(a);                       // <bit>, C++20: trailing zero bits (a is not 0 here)
        total += zeros;
        best = max<long long>(best, 1LL << zeros);
        // [endregion]
    }
    printf("%lld %lld\n", total, best);
}
