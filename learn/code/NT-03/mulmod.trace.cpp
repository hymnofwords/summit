#include <bits/stdc++.h>
using namespace std;
// 13 * 11 mod 17 by doubling: read 11 = 1011 in binary from the lowest bit.
int main() {
    unsigned long long a = 13, b = 11, m = 17, result = 0;
    printf("| bit of b | bit value | a now (13 * 2^i mod 17) | result after this bit |\n|---:|:---:|---:|---:|\n");
    for (int i = 0; b > 0; ++i, b >>= 1) {
        unsigned long long before = a;
        if (b & 1) result = (result + a) % m;
        printf("| %d | %llu | %llu | %llu |\n", i, b & 1, before, result);
        a = a * 2 % m;
    }
    printf("\nresult = %llu, and 13 * 11 = 143 = 8 * 17 + 7\n", result);
}
