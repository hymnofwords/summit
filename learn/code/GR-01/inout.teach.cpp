// One-way streets, teaching version.
// Input: n and m (1 <= n <= 10^5, 0 <= m <= 2*10^5), then m lines "u v": a one-way street from u to v (loops allowed).
// Output: four numbers: sources (in-degree 0, out-degree > 0), sinks (out-degree 0, in-degree > 0),
// balanced nodes (in-degree = out-degree > 0), and the largest value of (out-degree - in-degree) over all nodes.
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
struct Counts { int sources, sinks, balanced, largestSurplus; };

Counts classify(int n, const std::vector<int>& from, const std::vector<int>& to) {
    std::vector<int> in(n + 1, 0), out(n + 1, 0);
    for (size_t i = 0; i < from.size(); ++i) { ++out[from[i]]; ++in[to[i]]; }
    Counts c = {0, 0, 0, -(1 << 30)};
    for (int v = 1; v <= n; ++v) {
        if (in[v] == 0 && out[v] > 0) ++c.sources;
        if (out[v] == 0 && in[v] > 0) ++c.sinks;
        if (in[v] == out[v] && in[v] > 0) ++c.balanced;
        c.largestSurplus = std::max(c.largestSurplus, out[v] - in[v]);
    }
    return c;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> from(m), to(m);
    for (int i = 0; i < m; ++i) std::cin >> from[i] >> to[i];
    Counts c = classify(n, from, to);
    std::cout << c.sources << " " << c.sinks << " " << c.balanced << " " << c.largestSurplus << "\n";
}
