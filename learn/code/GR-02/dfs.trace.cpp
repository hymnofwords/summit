#include <bits/stdc++.h>
using namespace std;
// A depth-first search by hand: smallest neighbour first, on 5 nodes and the roads 1-2, 1-3, 2-4, 3-4, 4-5.
vector<vector<int>> adj(6);
vector<char> seen(6, 0);
vector<int> path;
int step = 0;
string pathText() { string s; for (size_t i = 0; i < path.size(); ++i) s += (i ? " > " : "") + to_string(path[i]); return s; }
void visit(int v) {
    seen[v] = 1; path.push_back(v);
    printf("| %d | enter %d | %s | first visit; look at its roads |\n", ++step, v, pathText().c_str());
    for (int w : adj[v]) {
        if (seen[w]) printf("| %d | at %d, road to %d | %s | %d was already seen: skip |\n", ++step, v, w, pathText().c_str(), w);
        else visit(w);
    }
    printf("| %d | finish %d | %s | no road left: step back |\n", ++step, v, pathText().c_str());
    path.pop_back();
}
int main() {
    int e[5][2] = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}};
    for (auto& p : e) { adj[p[0]].push_back(p[1]); adj[p[1]].push_back(p[0]); }
    printf("roads: 1-2, 1-3, 2-4, 3-4, 4-5; start at 1\n\n| step | event | path from the start | note |\n|---:|:---|:---|:---|\n");
    visit(1);
    printf("\nAll five nodes were entered. The path column is the recursion stack: it grows when the search goes deeper and shrinks when a node is finished.\n");
}
