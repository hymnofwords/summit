#include <bits/stdc++.h>
using namespace std;
// Data kept at the root: size, sum, smallest and largest value.
int p[6], sz[6]; long long sum[6], lo[6], hi[6];
int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
int main() {
    long long val[6] = {0, 4, 7, 1, 9, 3};
    for (int i = 1; i <= 5; ++i) p[i] = i, sz[i] = 1, sum[i] = lo[i] = hi[i] = val[i];
    printf("Five cities with values 4, 7, 1, 9, 3. Each root stores size, sum, smallest and largest value of its set.\n\n");
    printf("| step | call | new root | size | sum | smallest | largest |\n|:---:|:---|:---:|:---:|:---:|:---:|:---:|\n");
    int step = 0;
    for (auto [a, b] : vector<pair<int, int>>{{1, 2}, {3, 4}, {2, 3}, {5, 1}}) {
        int ra = find(a), rb = find(b);
        if (sz[ra] < sz[rb]) swap(ra, rb);
        p[rb] = ra; sz[ra] += sz[rb]; sum[ra] += sum[rb]; lo[ra] = min(lo[ra], lo[rb]); hi[ra] = max(hi[ra], hi[rb]);
        printf("| %d | unite(%d,%d) | %d | %d | %lld | %lld | %lld |\n", ++step, a, b, ra, sz[ra], sum[ra], lo[ra], hi[ra]);
    }
    printf("\nEach unite does one find per side and then merges two small records into one, so a unite costs about the same as without the extra data. At the end the whole set has size 5, sum 24, smallest 1 and largest 9, and any city can read this by calling find and looking at its root.\n");
}
