#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int a[6] = {4, 1, 1, 3, 2, 3}, p[7] = {0};
    for (int i = 0; i < 6; ++i) p[i + 1] = p[i] + a[i];
    printf("Values 4 1 1 3 2 3, two blocks. The best last cut for each length of prefix.\n\n| i | prefix sum | best cost | best cut j |\n|:---:|:---:|:---:|:---:|\n");
    for (int i = 2; i <= 6; ++i) {
        int best = INT_MAX, at = 0;
        for (int j = 1; j < i; ++j) { int v = p[j] * p[j] + (p[i] - p[j]) * (p[i] - p[j]); if (v < best) best = v, at = j; }
        printf("| %d | %d | %d | %d |\n", i, p[i], best, at);
    }
}
