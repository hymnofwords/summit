#include <bits/stdc++.h>
using namespace std;
// 3^13 mod 1000: 13 = 1101 in binary. The squares of 3 are 3, 9, 81, 561 (6561 mod 1000), 721 (561^2 = 314721 mod 1000 ...).
int main() {
    long long base = 3, e = 13, m = 1000, result = 1;
    printf("| step | e (binary) | low bit | base = 3^(2^i) mod 1000 | result |\n|---:|---:|:---:|---:|---:|\n");
    for (int i = 0; e > 0; ++i) {
        string bin; for (int k = 3; k >= 0; --k) bin += (char)('0' + (e >> k & 1));
        int bit = e & 1;
        long long usedBase = base;
        if (bit) result = result * base % m;
        printf("| %d | %lld (%s) | %d | %lld | %lld |\n", i, e, bin.c_str(), bit, usedBase, result);
        base = base * base % m;
        e >>= 1;
    }
    printf("\n3^13 = 1594323, and 1594323 mod 1000 = 323\n");
}
