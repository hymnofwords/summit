#include <bits/stdc++.h>
using namespace std;
// Share of d-digit numbers whose neighbouring digits differ by at most one.
int main() {
    printf("| digits d | d-digit numbers | with neighbouring digits within 1 | share |\n|---:|---:|---:|---:|\n");
    vector<long long> ending(10, 0);
    for (int x = 1; x <= 9; ++x) ending[x] = 1;
    long long all = 9;
    for (int d = 1; d <= 14; ++d) {
        long long total = 0;
        for (long long c : ending) total += c;
        if (d == 1 || d == 2 || d == 4 || d == 6 || d == 8 || d == 10 || d == 12 || d == 14)
            printf("| %d | %lld | %lld | %.5f |\n", d, all, total, (double)total / all);
        vector<long long> next(10, 0);
        for (int x = 0; x <= 9; ++x) for (int b = max(0, x - 1); b <= min(9, x + 1); ++b) next[x] += ending[b];
        ending.swap(next);
        all *= 10;
    }
}
