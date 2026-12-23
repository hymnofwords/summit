#include <iostream>
#include <vector>
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::vector<long long>> g(n, std::vector<long long>(m));
    while (q--) {
        int op;
        std::cin >> op;
        if (op == 1) {
            int r, c;
            long long v;
            std::cin >> r >> c >> v;
            g[r][c] += v;
        } else {
            int r1, c1, r2, c2;
            std::cin >> r1 >> c1 >> r2 >> c2;
            long long s = 0;
            for (int r = r1; r <= r2; ++r)
                for (int c = c1; c <= c2; ++c) s += g[r][c];
            std::cout << s << '\n';
        }
    }
}
