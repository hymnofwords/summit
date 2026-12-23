#include <bits/stdc++.h>
using namespace std;
// Splitting into k blocks: the number of possible cuts against the steps of the table.
int main() {
    printf("| n numbers | k blocks | possible ways to cut, C(n-1, k-1) | inner steps of the table | time at 10^9 simple steps per second |\n|---:|---:|---:|---:|---:|\n");
    for (auto [n, k] : vector<pair<int, int>>{{10, 3}, {30, 10}, {60, 20}, {120, 40}, {300, 100}}) {
        long double ways = 1;
        for (int i = 1; i <= k - 1; ++i) ways = ways * (n - k + i) / i;
        long long steps = 0;
        for (int j = 1; j <= k; ++j) for (int i = j; i <= n; ++i) steps += i - j + 1;
        printf("| %d | %d | %.3Le | %lld | %.4f seconds |\n", n, k, ways, steps, (double)steps / 1e9);
    }
}
