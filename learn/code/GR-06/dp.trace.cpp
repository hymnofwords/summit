#include <bits/stdc++.h>
using namespace std;
const vector<pair<int, int>> E = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}, {6, 7}, {5, 7}};
const int N = 7;
const long long D[] = {0, 2, 3, 1, 4, 2, 1, 2};
int main() {
    vector<vector<int>> after(N + 1);
    vector<int> waiting(N + 1, 0);
    for (auto [a, b] : E) after[a].push_back(b), ++waiting[b];
    vector<int> order;
    for (int v = 1; v <= N; ++v)
        if (!waiting[v]) order.push_back(v);
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : after[order[i]])
            if (--waiting[v] == 0) order.push_back(v);
    vector<long long> start(N + 1, 0), fin(N + 1, 0);
    long long len = 0;
    for (int u : order) {
        fin[u] = start[u] + D[u];
        len = max(len, fin[u]);
        for (int v : after[u]) start[v] = max(start[v], fin[u]);
    }
    vector<long long> lf(N + 1, len);
    for (int i = N - 1; i >= 0; --i)
        for (int v : after[order[i]]) lf[order[i]] = min(lf[order[i]], lf[v] - D[v]);
    printf("Durations of tasks 1 to 7: 2, 3, 1, 4, 2, 1, 2 days. A task starts when its last requirement is finished.\n\n");
    printf("| task | days | earliest start | earliest finish | latest finish | latest start | slack | critical |\n|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    int crit = 0;
    for (int v = 1; v <= N; ++v) {
        long long slack = lf[v] - fin[v];
        crit += slack == 0;
        printf("| %d | %lld | %lld | %lld | %lld | %lld | %lld | %s |\n", v, D[v], start[v], fin[v], lf[v], lf[v] - D[v], slack, slack == 0 ? "yes" : "no");
    }
    printf("\nThe project takes %lld days, and %d tasks (1, 2, 4, 6, 7) have no slack. Tasks 3 and 5 can slip by 2 and 4 days without moving the end.\n\n", len, crit);
    vector<long long> ways(N + 1, 0);
    ways[1] = 1;
    printf("Counting routes from task 1 along the requirement arrows, in the same order:\n\n| take | routes into each task after the step | \n|:---:|:---|\n");
    for (int u : order) {
        for (int v : after[u]) ways[v] += ways[u];
        string s;
        for (int v = 1; v <= N; ++v) s += (v > 1 ? "  " : "") + to_string(v) + ":" + to_string(ways[v]);
        printf("| %d | %s |\n", u, s.c_str());
    }
    printf("\nThere are %lld routes from task 1 to task 7. A task is finished (its count is final) at the moment it is taken, because every arrow into it comes from a task that was taken earlier.\n", ways[7]);
}
