#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int big = r.get(0, 9) == 0;
    int n = big ? r.get(60, 90) : r.get(1, 8), q = big ? r.get(60, 200) : r.get(1, 8);
    std::vector<int> label(n);
    std::iota(label.begin(), label.end(), 1);
    for (int i = n - 1; i > 0; --i) std::swap(label[i], label[r.get(0, i)]);
    int m = n > 1 ? r.get(0, 2 * n) : 0;
    std::cout << n << ' ' << m << ' ' << q << '\n';
    for (int i = 0; i < m; ++i) {
        int a = r.get(0, n - 2), b = r.get(a + 1, n - 1);
        std::cout << label[a] << ' ' << label[b] << '\n';
    }
    for (int i = 0; i < q; ++i) std::cout << r.get(1, n) << ' ' << r.get(1, n) << '\n';
}
