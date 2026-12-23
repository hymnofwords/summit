#include <bits/stdc++.h>
using namespace std;
// Union by size on six cities. Ties keep the first root.
int p[7], sz[7];
int find(int x) { while (p[x] != x) x = p[x]; return x; }
string state() {
    string s;
    for (int i = 1; i <= 6; ++i) s += to_string(p[i]) + " ";
    string z;
    for (int i = 1; i <= 6; ++i) z += (p[i] == i ? to_string(sz[i]) : string("-")) + " ";
    return "| " + s + "| " + z + "|";
}
int main() {
    for (int i = 1; i <= 6; ++i) p[i] = i, sz[i] = 1;
    printf("Six cities, each its own set. Ties keep the first root. The last two columns show parent[1..6] and, for roots, the size of the set ('-' for non-roots).\n\n");
    printf("| step | call | what happens | parent of 1..6 | size at roots |\n|:---:|:---|:---|:---:|:---:|\n");
    int step = 0;
    for (auto [a, b] : vector<pair<int, int>>{{1, 2}, {3, 4}, {5, 6}, {2, 4}, {6, 1}, {3, 5}}) {
        int ra = find(a), rb = find(b);
        string what;
        if (ra == rb) what = "already in one set";
        else {
            if (sz[ra] < sz[rb]) swap(ra, rb);
            p[rb] = ra; sz[ra] += sz[rb];
            what = "root " + to_string(rb) + " goes under root " + to_string(ra);
        }
        printf("| %d | unite(%d,%d) | %s %s\n", ++step, a, b, what.c_str(), state().c_str());
    }
    int h = 0;
    for (int x = 1; x <= 6; ++x) { int d = 0, y = x; while (p[y] != y) y = p[y], ++d; h = max(h, d); }
    printf("\nAfter step 5 all six cities are in one set whose root is city 1, and the deepest city is only %d link(s) below it. Step 6 finds nothing to do. A tree built this way can never be deeper than log2 of its size, and for six cities that means at most 2 links.\n", h);
}
