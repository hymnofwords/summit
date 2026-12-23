#include <bits/stdc++.h>
using namespace std;
// Wolf (1), goat (2), cabbage (3). The wolf must not be left with the goat, nor the goat with the cabbage.
int main() {
    int n = 3;
    vector<pair<int, int>> bad = {{1, 2}, {2, 3}};
    const char* NAME[3] = {"wolf", "goat", "cabbage"};
    auto safe = [&](int s) { int f = s >> n & 1; for (auto [a, b] : bad) { int sa = s >> (a - 1) & 1, sb = s >> (b - 1) & 1; if (sa == sb && sa != f) return false; } return true; };
    auto show = [&](int s) { string l, r; for (int i = 0; i < n; ++i) (s >> i & 1 ? r : l) += (string(s >> i & 1 ? r : l).empty() ? "" : " ") + string(NAME[i]); string F = (s >> n & 1) ? "right" : "left"; return "left: {" + l + "} right: {" + r + "} farmer " + F; };
    vector<int> dist(1 << (n + 1), -1), par(1 << (n + 1), -1), q = {0};
    dist[0] = 0;
    for (size_t head = 0; head < q.size(); ++head) {
        int s = q[head], f = s >> n & 1;
        for (int i = -1; i < n; ++i) {
            if (i >= 0 && (s >> i & 1) != f) continue;
            int t = s ^ (1 << n) ^ (i >= 0 ? 1 << i : 0);
            if (dist[t] < 0 && safe(t)) { dist[t] = dist[s] + 1; par[t] = s; q.push_back(t); }
        }
    }
    int goal = (1 << (n + 1)) - 1;
    vector<int> path;
    for (int s = goal; s != -1; s = par[s]) path.push_back(s);
    reverse(path.begin(), path.end());
    printf("A state is a mask of four bits: wolf, goat, cabbage and farmer, each 0 (left bank) or 1 (right bank). Of the 16 masks, some break a rule. The search from 0000 reaches the goal 1111 through these states:\n\n| crossings | state | bits (wolf goat cabbage farmer) |\n|:---:|:---|:---:|\n");
    for (size_t i = 0; i < path.size(); ++i) { int s = path[i]; printf("| %zu | %s | %d%d%d%d |\n", i, show(s).c_str(), s & 1, s >> 1 & 1, s >> 2 & 1, s >> 3 & 1); }
    int legal = 0; for (int s = 0; s < 16; ++s) legal += safe(s);
    int reached = 0; for (int s = 0; s < 16; ++s) reached += dist[s] >= 0;
    printf("\nAnswer: %d crossings. Of the 16 masks, %d are legal, and the search reaches %d of them. The surprising step is crossing 4, where the goat is brought back to the left bank: the shortest plan has to move backwards once.\n", dist[goal], legal, reached);
}
