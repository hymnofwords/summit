#include <bits/stdc++.h>
using namespace std;
// 3/4 + 5/6 modulo 13, two ways: invert each denominator, or add as ordinary fractions (19/12) and invert once.
int pw(int b, int e, int m) { int r = 1; for (; e; e >>= 1, b = b * b % m) if (e & 1) r = r * b % m; return r; }
int main() {
    const int p = 13;
    int i4 = pw(4, p - 2, p), i6 = pw(6, p - 2, p), i12 = pw(12, p - 2, p);
    printf("| step | value |\n|---|---:|\n");
    printf("| inverse of 4 (4^11 mod 13) | %d (check: 4 * %d = %d = 1 mod 13) |\n", i4, i4, 4 * i4);
    printf("| inverse of 6 (6^11 mod 13) | %d (check: 6 * %d = %d = 1 mod 13) |\n", i6, i6, 6 * i6);
    printf("| 3/4 = 3 * %d | %d |\n", i4, 3 * i4 % p);
    printf("| 5/6 = 5 * %d | %d |\n", i6, 5 * i6 % p);
    printf("| sum | %d |\n", (3 * i4 + 5 * i6) % p);
    printf("| other way: 3/4 + 5/6 = 19/12; inverse of 12 | %d |\n", i12);
    printf("| 19 * %d mod 13 | %d |\n", i12, 19 * i12 % p);
}
