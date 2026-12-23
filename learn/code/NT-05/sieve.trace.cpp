#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Values for 1 to 12.\n\n| n | phi | mu | divisors |\n|:---:|:---:|:---:|:---:|\n");
    for (int i = 1; i <= 12; ++i) {
        int phi = 0, d = 0, mu = 1, x = i;
        for (int j = 1; j <= i; ++j) { phi += gcd(i, j) == 1; d += i % j == 0; }
        for (int p = 2; p <= x; ++p) if (x % p == 0) { int e = 0; while (x % p == 0) x /= p, ++e; mu = e > 1 ? 0 : -mu; }
        printf("| %d | %d | %d | %d |\n", i, phi, mu, d);
    }
}
