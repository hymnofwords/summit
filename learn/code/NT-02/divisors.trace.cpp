#include <bits/stdc++.h>
using namespace std;
// d(360) and sigma(360) from 360 = 2^3 * 3^2 * 5, and the divisors as a grid.
int main() {
    vector<pair<int, int>> f = {{2, 3}, {3, 2}, {5, 1}};
    printf("| prime p | exponent e | choices for the exponent (e + 1) | 1 + p + ... + p^e |\n|---:|---:|---:|---:|\n");
    long long d = 1, s = 1;
    for (auto [p, e] : f) {
        long long term = 0, pw = 1;
        for (int i = 0; i <= e; ++i) { term += pw; pw *= p; }
        printf("| %d | %d | %d | %lld |\n", p, e, e + 1, term);
        d *= e + 1;
        s *= term;
    }
    printf("\nd(360) = 4 * 3 * 2 = %lld and sigma(360) = 15 * 13 * 6 = %lld.\n\n", d, s);
    vector<int> all;
    for (int a = 0, x = 1; a <= 3; ++a, x *= 2)
        for (int b = 0, y = 1; b <= 2; ++b, y *= 3)
            for (int c = 0, z = 1; c <= 1; ++c, z *= 5) all.push_back(x * y * z);
    sort(all.begin(), all.end());
    printf("The %zu divisors:", all.size());
    long long sum = 0;
    for (int v : all) { printf(" %d", v); sum += v; }
    printf("\n\nTheir sum is %lld.\n", sum);
}
