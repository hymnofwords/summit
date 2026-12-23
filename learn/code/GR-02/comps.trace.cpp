#include <bits/stdc++.h>
using namespace std;
// Components by scanning the nodes: 8 nodes, roads 1-2, 2-3, 4-5, 6-7, 7-8, 8-6.
int main() {
    int n = 8; vector<vector<int>> adj(n + 1);
    int e[6][2] = {{1, 2}, {2, 3}, {4, 5}, {6, 7}, {7, 8}, {8, 6}};
    for (auto& p : e) { adj[p[0]].push_back(p[1]); adj[p[1]].push_back(p[0]); }
    vector<int> label(n + 1, 0); int count = 0;
    printf("roads: 1-2, 2-3, 4-5, 6-7, 7-8, 8-6\n\n| scan reaches | label so far | what happens | nodes found by the search |\n|---:|:---|:---|:---|\n");
    for (int s = 1; s <= n; ++s) {
        string soFar; for (int v = 1; v <= n; ++v) soFar += (v > 1 ? " " : "") + (label[v] ? to_string(label[v]) : string(".")); 
        if (label[s]) { printf("| %d | %s | already in group %d: skip | none |\n", s, soFar.c_str(), label[s]); continue; }
        label[s] = ++count; vector<int> stack = {s}; string found = to_string(s);
        while (!stack.empty()) { int v = stack.back(); stack.pop_back(); for (int w : adj[v]) if (!label[w]) { label[w] = count; stack.push_back(w); found += ", " + to_string(w); } }
        printf("| %d | %s | new group %d: start a search | %s |\n", s, soFar.c_str(), count, found.c_str());
    }
    printf("\nFinal labels, node 1 to 8: "); for (int v = 1; v <= n; ++v) printf("%d ", label[v]);
    printf("\n%d groups. Two nodes are in the same group exactly when their labels are equal.\n", count);
}
