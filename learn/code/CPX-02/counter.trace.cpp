#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Eight increments of a four-bit counter.\n\n| step | counter | bits flipped | total flips | ones (saved coins) |\n|:---:|:---:|:---:|:---:|:---:|\n");
    int x = 0, total = 0;
    for (int s = 1; s <= 8; ++s) {
        int f = __builtin_popcount(x ^ (x + 1)); ++x; total += f;
        printf("| %d | %s | %d | %d | %d |\n", s, bitset<4>(x).to_string().c_str(), f, total, __builtin_popcount(x));
    }
    printf("\n%d flips for 8 increments, below 2 x 8 = 16.\n", total);
}
