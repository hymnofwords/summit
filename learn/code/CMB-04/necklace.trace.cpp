#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Four beads, two colours: how many strings does each rotation leave unchanged?\n\n| rotation | positions forced equal | unchanged strings |\n|:---:|:---|:---:|\n");
    const char* g[4] = {"none", "all four, one loop", "two loops of two", "all four, one loop"};
    int sum = 0;
    for (int r = 0; r < 4; ++r) {
        int cnt = 0;
        for (int m = 0; m < 16; ++m) cnt += (((m << r) | (m >> (4 - r))) & 15) == m;
        sum += cnt;
        printf("| %d | %s | %d |\n", r, g[r], cnt);
    }
    printf("\nAverage %d / 4 = %d necklaces.\n", sum, sum / 4);
}
