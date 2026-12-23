#include <bits/stdc++.h>
using namespace std;
// Popcount and parity of a few numbers.
int main() {
    printf("| x | binary | popcount | parity | trailing zeros | highest bit |\n|---:|:---:|---:|---:|---:|---:|\n");
    for (unsigned x : {1u, 5u, 6u, 7u, 40u, 255u, 1023u}) {
        string b; bool started = false;
        for (int k = 10; k >= 0; --k) { int bit = x >> k & 1; started |= bit; if (started) b += char('0' + bit); }
        printf("| %u | %s | %d | %d | %d | %d |\n", x, b.c_str(), __builtin_popcount(x), __builtin_parity(x), __builtin_ctz(x), 31 - __builtin_clz(x));
    }
}
