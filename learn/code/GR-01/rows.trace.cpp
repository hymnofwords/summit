#include <bits/stdc++.h>
using namespace std;
// Building compressed rows (start positions) from an edge list by counting.
int main() {
    int n = 4;
    vector<pair<int, int>> e = {{3, 1}, {1, 2}, {3, 4}, {1, 3}, {2, 4}, {3, 2}};
    vector<int> start(n + 2, 0);
    printf("directed edges, in input order: ");
    for (auto [u, v] : e) printf("%d->%d  ", u, v);
    printf("\n\n**Step 1: count the edges that leave each node** (stored one place to the right).\n\n| node | 1 | 2 | 3 | 4 |\n|---|---:|---:|---:|---:|\n| out-degree |");
    for (auto [u, v] : e) { (void)v; ++start[u + 1]; }
    for (int v = 1; v <= n; ++v) printf(" %d |", start[v + 1]);
    printf("\n\n**Step 2: running totals give the first place of each node.**\n\n");
    for (int v = 1; v <= n + 1; ++v) start[v] += start[v - 1];
    printf("| node | 1 | 2 | 3 | 4 | end |\n|---|---:|---:|---:|---:|---:|\n| start |");
    for (int v = 1; v <= n + 1; ++v) printf(" %d |", start[v]);
    printf("\n\n**Step 3: drop every edge into the next free place of its node.**\n\n| edge | node | goes to place | the array after the step |\n|:---:|:---:|---:|:---|\n");
    vector<int> next(start.begin(), start.end()), target(e.size(), 0), filled(e.size(), 0);
    for (auto [u, v] : e) {
        int place = next[u]++;
        target[place] = v; filled[place] = 1;
        string s;
        for (size_t i = 0; i < target.size(); ++i) s += (i ? " " : "") + (filled[i] ? to_string(target[i]) : string("."));
        printf("| %d->%d | %d | %d | %s |\n", u, v, u, place, s.c_str());
    }
    printf("\nNeighbours of node 3: places %d to %d of the array: ", start[3], start[4] - 1);
    for (int i = start[3]; i < start[4]; ++i) printf("%d ", target[i]);
    printf("(in the order the edges were given).\n");
}
