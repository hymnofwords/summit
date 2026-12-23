#include <bits/stdc++.h>
using namespace std;
// Ordered sums of n with parts 1..3 and no two equal neighbours; and the same sums when order does not matter.
int main() {
    int n = 6, k = 3;
    vector<vector<long long>> ends(n + 1, vector<long long>(k + 1, 0));
    vector<long long> total(n + 1, 0);
    total[0] = 1;
    printf("ends[s][p] = ordered sequences adding up to s whose last part is p. Rule: ends[s][p] = total[s-p] - ends[s-p][p].\n\n| s | last part 1 | last part 2 | last part 3 | total[s] |\n|---:|---:|---:|---:|---:|\n| 0 | - | - | - | 1 |\n");
    for (int s = 1; s <= n; ++s) {
        for (int p = 1; p <= k && p <= s; ++p) { ends[s][p] = total[s - p] - ends[s - p][p]; total[s] += ends[s][p]; }
        printf("| %d | %lld | %lld | %lld | %lld |\n", s, ends[s][1], ends[s][2], ends[s][3], total[s]);
    }
    printf("\nAll ordered sequences for s = 4:");
    function<void(int, int, string)> list = [&](int left, int last, string so) {
        if (left == 0) { printf(" [%s]", so.c_str()); return; }
        for (int p = 1; p <= k && p <= left; ++p) if (p != last) list(left - p, p, so + (so.empty() ? "" : " ") + to_string(p));
    };
    list(4, 0, "");
    printf("\n\nSums of 6 into different parts when order does not matter: ");
    function<void(int, int, string)> sets = [&](int left, int from, string so) {
        if (left == 0) { printf(" {%s}", so.c_str()); return; }
        for (int p = from; p <= left; ++p) sets(left - p, p + 1, so + (so.empty() ? "" : " + ") + to_string(p));
    };
    sets(6, 1, "");
    printf("\n");
}
