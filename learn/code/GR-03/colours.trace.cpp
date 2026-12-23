#include <bits/stdc++.h>
using namespace std;
// Directed graph with 6 nodes: 1->2, 1->3, 2->4, 3->4, 4->5, 5->3, 6->1. Three colours, depth-first from node 1.
int main() {
    int n = 6;
    vector<vector<int>> adj(n + 1);
    int e[7][2] = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}, {5, 3}, {6, 1}};
    for (auto& x : e) adj[x[0]].push_back(x[1]);
    vector<int> colour(n + 1, 0);
    const char* NAME[3] = {"white", "grey", "black"};
    printf("Arrows: 1->2, 1->3, 2->4, 3->4, 4->5, 5->3, 6->1. The search starts at node 1.\n\n| event | colours of nodes 1 to 6 (white, grey, black) | note |\n|:---|:---|:---|\n");
    bool found = false;
    function<void(int)> dfs = [&](int v) {
        if (found) return;
        colour[v] = 1;
        auto row = [&](string ev, string note) { string c; for (int i = 1; i <= n; ++i) c += (i > 1 ? " " : "") + string(NAME[colour[i]]).substr(0, 1); printf("| %s | %s | %s |\n", ev.c_str(), c.c_str(), note.c_str()); };
        row("enter " + to_string(v), "node " + to_string(v) + " turns grey: it is on the path");
        for (int w : adj[v]) {
            if (found) return;
            if (colour[w] == 1) { row("see arrow " + to_string(v) + "->" + to_string(w), "node " + to_string(w) + " is GREY: a cycle"); found = true; return; }
            if (colour[w] == 2) { row("see arrow " + to_string(v) + "->" + to_string(w), "node " + to_string(w) + " is black: finished, no cycle through it"); continue; }
            dfs(w);
        }
        if (found) return;
        colour[v] = 2;
        row("leave " + to_string(v), "node " + to_string(v) + " turns black");
    };
    dfs(1);
    printf("\nThe walk went 1, 2, 4, 5, 3, so the grey nodes were exactly the current path. The arrow 3->4 points to node 4, which is grey, so following arrows from 4 leads to 5, then 3, then back to 4: the cycle 4, 5, 3. Node 6 was never visited, and the search stopped as soon as the cycle appeared.\n");
}
