#include <bits/stdc++.h>
using namespace std;
const vector<pair<int, int>> E = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {5, 6}, {5, 7}, {3, 8}, {8, 9}};
const int N = 9;
vector<vector<int>> g(N + 1);
string show(const vector<int>& v) {
    if (v.empty()) return "(empty)";
    string s;
    for (size_t i = 0; i < v.size(); ++i) s += (i ? ", " : "") + to_string(v[i]);
    return s;
}
int main() {
    for (auto [a, b] : E) g[a].push_back(b), g[b].push_back(a);
    for (int v = 1; v <= N; ++v) sort(g[v].begin(), g[v].end());
    printf("An explicit stack with one pointer per town (`next`). The top of the stack is the town the recursive version would be inside.\n\n");
    printf("| step | stack (bottom to top) | what happens |\n|:---:|:---|:---|\n");
    vector<int> par(N + 1, 0), nxt(N + 1, 0), stack = {1}, finishOrder;
    int step = 0;
    printf("| %d | 1 | start at the root |\n", step);
    while (!stack.empty()) {
        int v = stack.back();
        string what;
        if (nxt[v] < (int)g[v].size()) {
            int c = g[v][nxt[v]++];
            if (c == par[v]) what = "neighbour " + to_string(c) + " of " + to_string(v) + " is the parent: skip";
            else par[c] = v, stack.push_back(c), what = "go down from " + to_string(v) + " to " + to_string(c) + " (push)";
        } else {
            stack.pop_back();
            finishOrder.push_back(v);
            what = "all neighbours of " + to_string(v) + " done: finish " + to_string(v) + " (pop)";
        }
        string st;
        for (size_t i = 0; i < stack.size(); ++i) st += (i ? " " : "") + to_string(stack[i]);
        printf("| %d | %s | %s |\n", ++step, st.empty() ? "(empty)" : st.c_str(), what.c_str());
    }
    printf("\nThe towns finish in the order %s. Every town finishes after everything below it: this is the order that bottom-up sums need.\n\n", show(finishOrder).c_str());
    // order + reverse
    vector<int> par2(N + 1, 0), ord = {1};
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par2[ord[i]]) par2[v] = ord[i], ord.push_back(v);
    vector<int> rev(ord.rbegin(), ord.rend());
    printf("The shorter way to the same kind of order. Listing the towns by a queue gives an order in which every parent comes before its children: %s. Read it backwards and every town comes before its parent: %s. Subtree sums are then one backwards loop.\n", show(ord).c_str(), show(rev).c_str());
}
