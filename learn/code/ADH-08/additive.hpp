#pragma once
#include <vector>

// An n x m table in which every 2 x 2 block has equal diagonal sums. Some cells are
// filled in; can the others be chosen to keep that true?
struct Known { int r, c; long long value; };
// [region solve]
// Every such table is table[i][j] = a[i] + b[j]. Unknown i < n is a[i], unknown n+j is -b[j],
// so a filled cell says: a[i] - (-b[j]) = value, a difference between two unknowns.
bool complete(int n, int m, const std::vector<Known>& known,
              std::vector<long long>& a, std::vector<long long>& b) {
    std::vector<std::vector<std::pair<int, long long>>> g(n + m);
    for (const auto& k : known) {
        g[k.r].push_back({n + k.c, -k.value});     // other = mine - value
        g[n + k.c].push_back({k.r, k.value});      // other = mine + value
    }
    std::vector<long long> x(n + m, 0);
    std::vector<char> seen(n + m, 0);
    for (int s = 0; s < n + m; ++s) {
        if (seen[s]) continue;
        seen[s] = 1;
        std::vector<int> todo{s};
        while (!todo.empty()) {
            int u = todo.back();
            todo.pop_back();
            for (auto [v, step] : g[u]) {
                if (!seen[v]) { seen[v] = 1; x[v] = x[u] + step; todo.push_back(v); }
                else if (x[v] != x[u] + step) return false;    // two routes disagree
            }
        }
    }
    a.assign(x.begin(), x.begin() + n);
    b.assign(m, 0);
    for (int j = 0; j < m; ++j) b[j] = -x[n + j];
    return true;
}
// [endregion]
