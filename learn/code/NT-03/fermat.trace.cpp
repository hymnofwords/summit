#include <bits/stdc++.h>
using namespace std;
// Powers of every a modulo 7: the sixth power is always 1, so the fifth power is the inverse.
int main() {
    const int p = 7;
    printf("| a | a^1 | a^2 | a^3 | a^4 | a^5 | a^6 | a * a^5 mod 7 |\n|---:|---:|---:|---:|---:|---:|---:|---:|\n");
    for (int a = 1; a < p; ++a) {
        printf("| %d |", a);
        int x = 1;
        int fifth = 0;
        for (int k = 1; k <= 6; ++k) { x = x * a % p; if (k == 5) fifth = x; printf(" %d |", x); }
        printf(" %d |\n", a * fifth % p);
    }
}
