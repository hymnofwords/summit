#include <bits/stdc++.h>
using namespace std;
// Ordered sums with no two equal neighbours (any part size) against sums of different parts (order irrelevant).
int main() {
    printf("| n | ordered sequences, parts 1..n, no equal neighbours | unordered sets of different parts |\n|---:|---:|---:|\n");
    for (int n : {5, 10, 15, 20, 25, 30, 35, 40}) {
        vector<vector<long long>> ends(n + 1, vector<long long>(n + 1, 0));
        vector<long long> total(n + 1, 0);
        total[0] = 1;
        for (int s = 1; s <= n; ++s) for (int p = 1; p <= s; ++p) { ends[s][p] = total[s - p] - ends[s - p][p]; total[s] += ends[s][p]; }
        vector<long long> ways(n + 1, 0);
        ways[0] = 1;
        for (int part = 1; part <= n; ++part) for (int s = n; s >= part; --s) ways[s] += ways[s - part];
        printf("| %d | %lld | %lld |\n", n, total[n], ways[n]);
    }
}
