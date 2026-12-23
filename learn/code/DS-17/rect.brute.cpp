#include <iostream>
#include <vector>
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::vector<long long>> g(n, std::vector<long long>(m));
    while (q--) {
        int op, r1, c1, r2, c2;
        std::cin >> op >> r1 >> c1 >> r2 >> c2;
        long long v = 0, s = 0;
        if (op == 1) std::cin >> v;
        for (int r = r1; r <= r2; ++r)
            for (int c = c1; c <= c2; ++c) s += (g[r][c] += v);
        if (op == 2) std::cout << s << '\n';
    }
}
