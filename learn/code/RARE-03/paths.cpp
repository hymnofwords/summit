// Second method for larger graphs: one shortest-augmenting-path flow per pair, on a matrix.
#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
#include "read.hpp"

int main() {
    Input in = read_network();
    int n = in.n;
    std::vector<std::vector<long long>> cap(n, std::vector<long long>(n, 0));
    for (const Edge& e : in.edges) {
        cap[e.u][e.v] += e.w;
        cap[e.v][e.u] += e.w;
    }
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b) {
            auto left = cap;
            long long total = 0;
            while (true) {
                std::vector<int> from(n, -1), queue{a};
                from[a] = a;
                for (std::size_t i = 0; i < queue.size(); ++i)
                    for (int v = 0; v < n; ++v)
                        if (from[v] < 0 && left[queue[i]][v] > 0) {
                            from[v] = queue[i];
                            queue.push_back(v);
                        }
                if (from[b] < 0) break;
                long long add = LLONG_MAX;
                for (int v = b; v != a; v = from[v]) add = std::min(add, left[from[v]][v]);
                for (int v = b; v != a; v = from[v]) {
                    left[from[v]][v] -= add;
                    left[v][from[v]] += add;
                }
                total += add;
            }
            std::cout << total << ' ';
        }
    std::cout << '\n';
}
