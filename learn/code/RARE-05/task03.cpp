// Counts groups of four mutually joined vertices in a planar graph.
#include "peel.hpp"

int main() {
    std::vector<std::vector<int>> near = read_graph(false);
    Peel peel(near);
    int n = int(near.size());
    std::vector<std::vector<int>> later(n);  // neighbours removed after v: at most 5 each
    for (int v = 0; v < n; ++v)
        for (int to : near[v])
            if (peel.rank[to] > peel.rank[v]) later[v].push_back(to);
    auto joined = [&](int a, int b) {
        if (peel.rank[a] > peel.rank[b]) std::swap(a, b);
        return std::find(later[a].begin(), later[a].end(), b) != later[a].end();
    };
    long long found = 0;
    for (int v = 0; v < n; ++v) {
        const std::vector<int>& up = later[v];
        int k = int(up.size());
        for (int i = 0; i < k; ++i)
            for (int j = i + 1; j < k; ++j)
                for (int l = j + 1; l < k; ++l)
                    found += joined(up[i], up[j]) && joined(up[i], up[l]) && joined(up[j], up[l]);
    }
    std::cout << found << '\n';
}
