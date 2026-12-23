// Neighbour lists from an edge list, contest version: the same arrays, built once and walked with a plain loop.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> from(m), to(m);
    for (int i = 0; i < m; ++i) scanf("%d %d", &from[i], &to[i]);
    // [region snippet]
    vector<int> start(n + 2, 0), target(m), fill;
    for (int u : from) ++start[u + 1];
    for (int v = 1; v <= n + 1; ++v) start[v] += start[v - 1];
    fill.assign(start.begin(), start.end());
    for (int i = 0; i < m; ++i) target[fill[from[i]]++] = to[i];
    // [endregion]
    string out;
    for (int v = 1; v <= n; ++v) {
        out += to_string(start[v + 1] - start[v]);
        for (int i = start[v]; i < start[v + 1]; ++i) out += " " + to_string(target[i]);
        out += "\n";
    }
    fputs(out.c_str(), stdout);
}
