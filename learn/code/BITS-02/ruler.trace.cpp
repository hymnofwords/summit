#include <bits/stdc++.h>
using namespace std;
// For x = 1..16: the binary form, the lowest set bit x & -x, and its index.
int main() {
    printf("| x | binary | x & -x | index of the lowest 1 |\n|---:|:---:|---:|---:|\n");
    for (int x = 1; x <= 16; ++x) {
        string b; for (int k = 4; k >= 0; --k) b += char('0' + (x >> k & 1));
        printf("| %d | %s | %d | %d |\n", x, b.c_str(), x & -x, __builtin_ctz(x));
    }
}
