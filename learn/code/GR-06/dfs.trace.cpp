#include <bits/stdc++.h>
using namespace std;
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
    for (auto [a, b] : E) after[a].push_back(b);
    printf("Depth-first search from task 1, trying the tasks after each task in the order they were written. A task is finished when every task after it is finished.\n\n");
    printf("| clock | event | path (stack) after the event | finished list so far |\n|:---:|:---|:---|:---|\n");
    vector<int> stack = {1}, next(N + 1, 0), fin, enter(N + 1, 0), leave(N + 1, 0);
    vector<bool> seen(N + 1, false);
    seen[1] = true;
    int clock = 1;
    enter[1] = clock;
    printf("| %d | enter 1 | %s | %s |\n", clock, show(stack).c_str(), show(fin).c_str());
    for (int s = 1; s <= N; ++s) {
        if (!seen[s]) {
            seen[s] = true;
            stack = {s};
            enter[s] = ++clock;
            printf("| %d | enter %d | %s | %s |\n", clock, s, show(stack).c_str(), show(fin).c_str());
        }
        while (!stack.empty()) {
            int u = stack.back();
            if (next[u] < (int)after[u].size()) {
                int v = after[u][next[u]++];
                if (!seen[v]) {
                    seen[v] = true;
                    stack.push_back(v);
                    enter[v] = ++clock;
                    printf("| %d | enter %d | %s | %s |\n", clock, v, show(stack).c_str(), show(fin).c_str());
                }
            } else {
                fin.push_back(u);
                stack.pop_back();
                leave[u] = ++clock;
                printf("| %d | finish %d | %s | %s |\n", clock, u, show(stack).c_str(), show(fin).c_str());
            }
        }
    }
    vector<int> order(fin.rbegin(), fin.rend());
    printf("\nFinishing order: %s. Read backwards it gives the order %s.\n\n", show(fin).c_str(), show(order).c_str());
    vector<int> pos(N + 1);
    for (int i = 0; i < N; ++i) pos[order[i]] = i + 1;
    printf("| requirement a before b | position of a | position of b | respected |\n|:---:|:---:|:---:|:---:|\n");
    for (auto [a, b] : E) printf("| %d before %d | %d | %d | %s |\n", a, b, pos[a], pos[b], pos[a] < pos[b] ? "yes" : "NO");
    printf("\nEvery requirement goes from an earlier position to a later one. The reason is that a task always finishes after every task that comes after it, so in the finishing list it stands to the right of them.\n");
}
