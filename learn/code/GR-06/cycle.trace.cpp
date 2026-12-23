#include <bits/stdc++.h>
using namespace std;
// The running example with one more requirement: 6 before 3, announced as the eighth.
const vector<pair<int, int>> E = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}, {6, 3}, {6, 7}, {5, 7}};
const int N = 7;
string show(const vector<int>& v) {
    if (v.empty()) return "(empty)";
    string s;
    for (size_t i = 0; i < v.size(); ++i) s += (i ? ", " : "") + to_string(v[i]);
    return s;
}
int main() {
    printf("Requirements in the order announced: 1-2, 1-3, 2-4, 3-4, 3-5, 4-6, 5-6, 6-3, 6-7, 5-7. The eighth one, 6 before 3, closes the cycle 3, 4, 6, 3.\n\n");
    printf("| step | task taken | counters of the tasks not yet taken |\n|:---:|:---:|:---|\n");
    vector<vector<int>> after(N + 1);
    vector<int> waiting(N + 1, 0);
    for (auto [a, b] : E) after[a].push_back(b), ++waiting[b];
    vector<int> order;
    vector<bool> taken(N + 1, false);
    auto counters = [&]() {
        string s;
        for (int v = 1; v <= N; ++v)
            if (!taken[v]) s += (s.empty() ? "" : "  ") + to_string(v) + ":" + to_string(waiting[v]);
        return s;
    };
    printf("| 0 | none | %s |\n", counters().c_str());
    for (int v = 1; v <= N; ++v)
        if (!waiting[v]) order.push_back(v);
    int step = 0;
    for (size_t i = 0; i < order.size(); ++i) {
        taken[order[i]] = true;
        for (int v : after[order[i]])
            if (--waiting[v] == 0) order.push_back(v);
        printf("| %d | %d | %s |\n", ++step, order[i], counters().c_str());
    }
    vector<int> blocked;
    for (int v = 1; v <= N; ++v)
        if (!taken[v]) blocked.push_back(v);
    printf("\nThe queue is empty after %d tasks, but %d tasks were never taken: %s. Each of them still waits for something. Tasks 3, 4 and 6 wait for each other in a circle; tasks 5 and 7 wait for tasks of that circle.\n\n", (int)order.size(), (int)blocked.size(), show(blocked).c_str());
    printf("A depth-first search with three colours finds an actual cycle. Colour 1 means on the current path, colour 2 means finished.\n\n| step | event | path |\n|:---:|:---|:---|\n");
    vector<int> colour(N + 1, 0), next(N + 1, 0), path = {1};
    colour[1] = 1;
    int s = 0;
    printf("| %d | enter 1 | %s |\n", ++s, show(path).c_str());
    while (!path.empty()) {
        int u = path.back();
        if (next[u] < (int)after[u].size()) {
            int v = after[u][next[u]++];
            if (colour[v] == 1) {
                vector<int> cyc(find(path.begin(), path.end(), v), path.end());
                cyc.push_back(v);
                printf("| %d | from %d the edge to %d meets a colour 1 task | %s |\n", ++s, u, v, show(path).c_str());
                printf("\nThe path from %d to the end closes the cycle: %s.\n", v, show(cyc).c_str());
                return 0;
            }
            if (colour[v] == 0) {
                colour[v] = 1;
                path.push_back(v);
                printf("| %d | enter %d | %s |\n", ++s, v, show(path).c_str());
            }
        } else {
            colour[u] = 2;
            path.pop_back();
            printf("| %d | finish %d | %s |\n", ++s, u, show(path).c_str());
        }
    }
}
