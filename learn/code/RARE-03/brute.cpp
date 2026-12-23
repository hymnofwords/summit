// Every pair's minimum cut by trying all 2^n splits. No flow at all.
#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
#include "read.hpp"

int main() {
    Input in = read_network();
    int n = in.n;
    std::vector<long long> cut(1 << n, 0);
    for (int set = 0; set < (1 << n); ++set)
        for (const Edge& e : in.edges)
            if ((set >> e.u & 1) != (set >> e.v & 1)) cut[set] += e.w;
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b) {
            long long best = LLONG_MAX;
            for (int set = 0; set < (1 << n); ++set)
                if ((set >> a & 1) && !(set >> b & 1)) best = std::min(best, cut[set]);
            std::cout << best << ' ';
        }
    std::cout << '\n';
}
