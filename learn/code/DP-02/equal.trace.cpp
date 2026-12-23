#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 5;
    vector<array<long long, 2>> ways(n, {0, 0});
    ways[0] = {1, 1};
    printf("Binary strings of length up to %d. The state is (number of equal neighbouring pairs so far e, last bit b). Each cell shows the count of strings ending in 0 / ending in 1.\n\n| length | e = 0 | e = 1 | e = 2 | e = 3 | e = 4 |\n|:---:|:---:|:---:|:---:|:---:|:---:|\n", n);
    for (int len = 1; len <= n; ++len) {
        printf("| %d |", len);
        for (int e = 0; e < n; ++e) printf(" %lld / %lld |", ways[e][0], ways[e][1]);
        printf("\n");
        if (len == n) break;
        vector<array<long long, 2>> next(n, {0, 0});
        for (int e = 0; e < n; ++e)
            for (int b = 0; b < 2; ++b) next[e][b] = ways[e][1 - b] + (e ? ways[e - 1][b] : 0);
        ways.swap(next);
    }
    long long tot = 0;
    for (int e = 0; e < n; ++e) tot += ways[e][0] + ways[e][1];
    printf("\nAll %lld strings of length %d are counted (2^%d = %d). Exactly 2 equal pairs: %lld strings.\n", tot, n, n, 1 << n, ways[2][0] + ways[2][1]);
}
