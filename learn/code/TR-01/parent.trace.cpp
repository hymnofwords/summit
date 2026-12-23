#include <bits/stdc++.h>
using namespace std;
// Rooting at node 1 with a stack: what is on the stack and what the parent array holds after each step.
int main() {
    int n = 7;
    vector<pair<int, int>> e = {{3, 1}, {2, 5}, {1, 2}, {6, 3}, {2, 4}, {3, 7}};
    vector<vector<int>> adj(n + 1);
    for (auto [a, b] : e) { adj[a].push_back(b); adj[b].push_back(a); }
    printf("edges: 3-1, 2-5, 1-2, 6-3, 2-4, 3-7\n\n| step | node taken | neighbours (parent skipped) | stack afterwards | parent of 1..7 (0 = none yet) |\n|---:|---:|:---|:---|:---|\n");
    vector<int> parent(n + 1, 0), stack = {1};
    int step = 0;
    auto st = [&]() { string s = "["; for (size_t i = 0; i < stack.size(); ++i) s += (i ? ", " : "") + to_string(stack[i]); return s + "]"; };
    auto pa = [&]() { string s; for (int v = 1; v <= n; ++v) s += (v > 1 ? " " : "") + to_string(parent[v]); return s; };
    while (!stack.empty()) {
        int v = stack.back(); stack.pop_back();
        string pushed;
        for (int w : adj[v]) if (w != parent[v]) { parent[w] = v; stack.push_back(w); pushed += (pushed.empty() ? "" : ", ") + to_string(w); }
        printf("| %d | %d | %s | %s | %s |\n", ++step, v, pushed.empty() ? "none" : pushed.c_str(), st().c_str(), pa().c_str());
    }
    printf("\nAncestors of node 7 by climbing: 7");
    for (int x = parent[7]; x; x = parent[x]) printf(" -> %d", x);
    printf("\n");
}
