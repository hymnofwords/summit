// Consistent statements, teaching version: a depth-first search that carries "same or different" along every statement.
// Input: n m, then m statements a b s about n people, each of whom is in team 1 or team 2.
// s = 0 says "a and b are in the same team", s = 1 says "a and b are in different teams". A person may be mentioned with themselves.
// Output: YES if some assignment of teams makes every statement true, otherwise NO.
#include <iostream>
#include <vector>
// [region solve]
struct Statement { int to, different; };
std::vector<std::vector<Statement>> adj;
std::vector<int> team;                             // -1 = unknown, otherwise 0 or 1
bool consistent = true;

void assign(int v, int t) {
    team[v] = t;
    for (auto [w, different] : adj[v]) {
        int wanted = t ^ different;                // the team the statement forces on w
        if (team[w] == -1) assign(w, wanted);
        else if (team[w] != wanted) consistent = false;
    }
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    adj.assign(n + 1, {});
    team.assign(n + 1, -1);
    for (int i = 0; i < m; ++i) {
        int a, b, s;
        std::cin >> a >> b >> s;
        adj[a].push_back({b, s});
        adj[b].push_back({a, s});
    }
    for (int v = 1; v <= n; ++v)
        if (team[v] == -1) assign(v, 0);
    std::cout << (consistent ? "YES" : "NO") << "\n";
}
