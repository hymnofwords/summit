#include <algorithm>
#include <climits>
#include <iostream>
#include "read.hpp"

int main() {
    Input in = read_network();
    int n = in.n;
    long long total = 0;
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b) {
            long long best = LLONG_MAX;
            for (int set = 0; set < (1 << n); ++set) {
                if (!(set >> a & 1) || (set >> b & 1)) continue;
                long long cut = 0;
                for (const Edge& e : in.edges)
                    if ((set >> e.u & 1) != (set >> e.v & 1)) cut += e.w;
                best = std::min(best, cut);
            }
            total += best;
        }
    std::cout << total << '\n';
}
