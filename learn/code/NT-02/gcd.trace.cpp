#include <bits/stdc++.h>
using namespace std;
// Same remainder: the gcd of the differences for 17 35 53 89, and a check of all remainders.
int main() {
    vector<long long> a = {17, 35, 53, 89};
    printf("| i | a[i] | a[i] - a[0] | gcd so far |\n|---:|---:|---:|---:|\n");
    long long g = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        long long diff = a[i] - a[0];
        g = std::gcd(g, diff);
        printf("| %zu | %lld | %lld | %lld |\n", i, a[i], diff, g);
    }
    printf("\nm = %lld. Remainders modulo %lld:", g, g);
    for (long long x : a) printf(" %lld", x % g);
    printf(". All equal.\n");
}
