#include <bits/stdc++.h>
using namespace std;
// Random cable networks with repeated cables. Three depth-first checks for "is there a loop":
// A: a node seen again counts as a loop, and only the parent ROOM is skipped.
// B: only a node on the current path (grey) counts as a loop, and only the parent ROOM is skipped.
// C: only a node on the current path counts, and the parent CABLE is skipped by its number.
int main() {
    mt19937_64 rng(41);
    printf("| rooms | cables | networks tried | has a loop (true answer) | check A wrong | check B wrong | check C wrong |\n|---:|---:|---:|---:|---:|---:|---:|\n");
    for (auto [n, m] : vector<pair<int, int>>{{4, 3}, {6, 4}, {8, 5}, {10, 7}}) {
        int tried = 4000, loops = 0, wrongA = 0, wrongB = 0, wrongC = 0;
        for (int t = 0; t < tried; ++t) {
            vector<pair<int, int>> e;
            for (int i = 0; i < m; ++i) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n)});
            vector<vector<pair<int, int>>> adj(n + 1);
            for (int i = 0; i < m; ++i) { adj[e[i].first].push_back({e[i].second, i}); adj[e[i].second].push_back({e[i].first, i}); }
            bool truth = false;                               // a cable lies on a loop if its ends stay connected without it
            for (int skip = 0; skip < m && !truth; ++skip) {
                vector<char> seen(n + 1, 0); vector<int> st = {e[skip].first}; seen[e[skip].first] = 1;
                while (!st.empty()) { int v = st.back(); st.pop_back(); for (auto [w, id] : adj[v]) if (id != skip && !seen[w]) seen[w] = 1, st.push_back(w); }
                truth = seen[e[skip].second];
            }
            auto check = [&](int kind) {
                vector<char> seen(n + 1, 0), onPath(n + 1, 0);
                function<bool(int, int, int)> dfs = [&](int v, int parentRoom, int parentCable) {
                    seen[v] = onPath[v] = 1;
                    for (auto [w, id] : adj[v]) {
                        if (kind == 2 ? id == parentCable : w == parentRoom) continue;
                        if (kind == 0 ? seen[w] : onPath[w]) { onPath[v] = 0; return true; }
                        if (!seen[w] && dfs(w, v, id)) return true;
                    }
                    onPath[v] = 0;
                    return false;
                };
                for (int v = 1; v <= n; ++v) if (!seen[v] && dfs(v, 0, -1)) return true;
                return false;
            };
            loops += truth; wrongA += check(0) != truth; wrongB += check(1) != truth; wrongC += check(2) != truth;
        }
        printf("| %d | %d | %d | %d | %d | %d | %d |\n", n, m, tried, loops, wrongA, wrongB, wrongC);
    }
    printf("\nCheck A still answers yes or no correctly, because the parent room meets the second cable later on its own list. Check B, the version that only trusts nodes on the current path (the version that can print the loop), misses loops made of two cables between the same pair of rooms. Skipping the parent cable by its number is right in every case.\n");
}
