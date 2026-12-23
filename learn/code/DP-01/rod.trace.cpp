#include <bits/stdc++.h>
using namespace std;
// Rod cutting with prices for lengths 1..8: 1 5 8 9 10 17 17 20.
int main() {
    vector<long long> price = {0, 1, 5, 8, 9, 10, 17, 17, 20};
    int n = 8;
    vector<long long> best(n + 1, 0);
    vector<int> first(n + 1, 0);
    printf("prices of pieces of length 1..8: 1 5 8 9 10 17 17 20\n\n| rod length | best revenue | length of the first piece | the rest is a rod of length |\n|---:|---:|---:|---:|\n");
    printf("| 0 | 0 | - | - |\n");
    for (int len = 1; len <= n; ++len) {
        for (int f = 1; f <= len; ++f)
            if (price[f] + best[len - f] > best[len]) { best[len] = price[f] + best[len - f]; first[len] = f; }
        printf("| %d | %lld | %d | %d |\n", len, best[len], first[len], len - first[len]);
    }
    printf("\nCuts for length 8: ");
    for (int len = n; len > 0; len -= first[len]) printf("%d ", first[len]);
    printf("-> pieces sell for the total %lld.\n", best[n]);
}
