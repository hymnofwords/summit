#include <bits/stdc++.h>
using namespace std;
// How many multiplications does halving the exponent need, against multiplying one by one?
int main() {
    printf("| exponent e | multiplications by halving | multiplications one by one |\n|---:|---:|---:|\n");
    for (unsigned long long e : {10ULL, 1000ULL, 1000000ULL, 1000000000ULL, 1000000000000ULL, 1000000000000000000ULL}) {
        int bits = 64 - __builtin_clzll(e), ones = __builtin_popcountll(e);
        // squarings: one per bit; extra multiplications: one per set bit
        printf("| %llu | %d | %llu |\n", e, bits + ones, e - 1);
    }
}
