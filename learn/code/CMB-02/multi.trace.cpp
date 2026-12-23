#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("BANANA: place one letter group at a time.\n\n| letter | copies | free places | ways = C(free, copies) | product so far |\n|:---:|:---:|:---:|:---:|:---:|\n");
    int cnt[3] = {3, 1, 2}; const char* n = "ABN"; int left = 6; long long prod = 1;
    for (int i = 0; i < 3; ++i) {
        long long c = 1;
        for (int k = 1; k <= cnt[i]; ++k) c = c * (left - k + 1) / k;
        prod *= c;
        printf("| %c | %d | %d | %lld | %lld |\n", n[i], cnt[i], left, c, prod);
        left -= cnt[i];
    }
    printf("\n6! / (3! 1! 2!) = 720 / 12 = %d.\n", 720 / 12);
}
