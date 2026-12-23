// Independent check of the claim: a split with the most crossing edges leaves everybody satisfied.
#include <iostream>
#include <utility>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> e(m);
    for (auto& [u, v] : e) std::cin >> u >> v, --u, --v;
    int best = -1, mask = 0;
    for (int s = 0; s < (1 << n); ++s) {
        int c = 0;
        for (auto [u, v] : e) c += (s >> u & 1) != (s >> v & 1);
        if (c > best) best = c, mask = s;
    }
    bool ok = 2 * best >= m;
    for (int x = 0; x < n; ++x) {
        int same = 0, other = 0;
        for (auto [u, v] : e)
            if (u == x || v == x) ((mask >> u & 1) == (mask >> v & 1) ? same : other)++;
        ok = ok && other >= same;
    }
    std::cout << (ok ? "OK" : "BAD") << '\n';
}
