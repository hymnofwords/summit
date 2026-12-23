#include <bits/stdc++.h>
using namespace std;
// Running example: 7 tasks, requirements a b meaning "a before b".
const vector<pair<int, int>> E = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}, {6, 7}, {5, 7}};
const int N = 7;
string show(const vector<int>& v) {
    if (v.empty()) return "(empty)";
    string s;
    for (size_t i = 0; i < v.size(); ++i) s += (i ? ", " : "") + to_string(v[i]);
    return s;
}
int main() {
    vector<vector<int>> after(N + 1);
    vector<int> waiting(N + 1, 0);
    for (auto [a, b] : E) after[a].push_back(b), ++waiting[b];
    printf("Requirements (a before b): 1-2, 1-3, 2-4, 3-4, 3-5, 4-6, 5-6, 6-7, 5-7. The counter of a task is the number of requirements still unmet. The queue holds the tasks whose counter is 0.\n\n");
    printf("| step | task taken | counters after the step (tasks not yet queued) | queue after the step | order so far |\n|:---:|:---:|:---|:---|:---|\n");
    queue<int> q;
    vector<bool> queued(N + 1, false);
    vector<int> order;
    auto counters = [&]() {
        string s;
        for (int v = 1; v <= N; ++v)
            if (!queued[v]) s += (s.empty() ? "" : "  ") + to_string(v) + ":" + to_string(waiting[v]);
        return s.empty() ? string("(none)") : s;
    };
    for (int v = 1; v <= N; ++v)
        if (waiting[v] == 0) q.push(v), queued[v] = true;
    auto queueText = [&]() {
        vector<int> v;
        queue<int> c = q;
        while (!c.empty()) v.push_back(c.front()), c.pop();
        return show(v);
    };
    printf("| 0 | none yet | %s | %s | (empty) |\n", counters().c_str(), queueText().c_str());
    int step = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : after[u])
            if (--waiting[v] == 0) q.push(v), queued[v] = true;
        printf("| %d | %d | %s | %s | %s |\n", ++step, u, counters().c_str(), queueText().c_str(), show(order).c_str());
    }
    printf("\nAll 7 tasks were taken, so the requirements have no cycle. Task 6 became ready only at step 5, when both 4 and 5 had been taken; task 7 became ready right after 6.\n\n");
    // waves
    printf("The same run in rounds. Each round takes every task that is ready at its start:\n\n| round | tasks in the round | released for the next round |\n|:---:|:---|:---|\n");
    waiting.assign(N + 1, 0);
    for (auto [a, b] : E) ++waiting[b];
    vector<int> cur;
    for (int v = 1; v <= N; ++v)
        if (waiting[v] == 0) cur.push_back(v);
    int round = 0, widest = 0;
    while (!cur.empty()) {
        vector<int> nxt;
        for (int u : cur)
            for (int v : after[u])
                if (--waiting[v] == 0) nxt.push_back(v);
        widest = max(widest, (int)cur.size());
        printf("| %d | %s | %s |\n", ++round, show(cur).c_str(), show(nxt).c_str());
        cur = nxt;
    }
    printf("\nThere are %d rounds, and the widest round holds %d tasks. The number of rounds is the number of tasks on the longest chain of requirements.\n", round, widest);
}
