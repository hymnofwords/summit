#include <bits/stdc++.h>
using namespace std;
// Jugs of 3 and 5 litres, target 4 litres: the search level by level, then the path back from the goal.
int main() {
    int A = 3, B = 5, T = 4;
    map<pair<int, int>, int> dist; map<pair<int, int>, pair<int, int>> par; map<pair<int, int>, string> how;
    vector<pair<int, int>> q = {{0, 0}}; dist[{0, 0}] = 0;
    pair<int, int> goal = {-1, -1};
    for (size_t head = 0; head < q.size() && goal.first < 0; ++head) {
        auto [a, b] = q[head];
        if (a == T || b == T) { goal = {a, b}; break; }
        int x = min(a, B - b), y = min(b, A - a);
        vector<tuple<int, int, string>> nx = {{A, b, "fill the 3-litre jug"}, {a, B, "fill the 5-litre jug"}, {0, b, "empty the 3-litre jug"}, {a, 0, "empty the 5-litre jug"}, {a - x, b + x, "pour 3 into 5"}, {a + y, b - y, "pour 5 into 3"}};
        for (auto& [na, nb, s] : nx) if (!dist.count({na, nb})) { dist[{na, nb}] = dist[{a, b}] + 1; par[{na, nb}] = {a, b}; how[{na, nb}] = s; q.push_back({na, nb}); }
    }
    printf("States are (litres in the 3-litre jug, litres in the 5-litre jug). The search stops at the first state with 4 litres in a jug.\n\n| level | states first reached at this level |\n|:---:|:---|\n");
    int last = -1; string row;
    for (auto& s : q) {
        int d = dist[s];
        if (d != last) { if (last >= 0) printf("| %d | %s |\n", last, row.c_str()); row.clear(); last = d; }
        row += (row.empty() ? "" : " ") + string("(") + to_string(s.first) + "," + to_string(s.second) + ")";
        if (s == goal) break;
    }
    printf("| %d | %s |\n", last, row.c_str());
    vector<pair<int, int>> path; for (auto s = goal; s != make_pair(0, 0); s = par[s]) path.push_back(s); path.push_back({0, 0}); reverse(path.begin(), path.end());
    printf("\nThe way back from the goal through the parents:\n\n| operation | state after it |\n|:---|:---:|\n| start | (0,0) |\n");
    for (size_t i = 1; i < path.size(); ++i) printf("| %s | (%d,%d) |\n", how[path[i]].c_str(), path[i].first, path[i].second);
    printf("\nThe answer is %d operations. Two situations with different litres are different states, even though they may sit in the same cell of the picture; the number of states is (3 + 1) * (5 + 1) = 24 at most.\n", dist[goal]);
}
