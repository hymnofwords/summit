#include <bits/stdc++.h>
using namespace std;
int main() {
    int cost[4] = {5, 4, 6, 9}, has[4] = {3, 6, 4, 7};
    int dp[8]; for (int& x : dp) x = 999; dp[0] = 0;
    printf("Three skills. A has skills 1,2 (cost 5), B has 2,3 (cost 4), C has 3 (cost 6), D has all three (cost 9).\n\n| person added | 000 | 001 | 010 | 011 | 100 | 101 | 110 | 111 |\n|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    auto row = [&](const char* n) { printf("| %s |", n); for (int x : dp) if (x < 999) printf(" %d |", x); else printf(" - |"); printf("\n"); };
    row("nobody");
    const char* names[4] = {"A", "B", "C", "D"};
    for (int p = 0; p < 4; ++p) { for (int s = 7; s >= 0; --s) dp[s | has[p]] = min(dp[s | has[p]], dp[s] + cost[p]); row(names[p]); }
}
