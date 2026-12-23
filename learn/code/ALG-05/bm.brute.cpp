#include <vector>
#include "io.hpp"
// Try lengths 0, 1, 2, ... and solve each linear system by elimination.
int main() {
    int n;
    std::cin >> n;
    Poly s = read_poly(n);
    for (int len = 0; len <= n; ++len) {
        std::vector<Poly> m;
        for (int i = len; i < n; ++i) {
            Poly row(len + 1);
            for (int j = 0; j < len; ++j) row[j] = s[i - 1 - j];
            row[len] = s[i];
            m.push_back(row);
        }
        std::vector<int> pivot;
        int rank = 0;
        for (int col = 0; col < len; ++col) {
            int r = rank;
            while (r < static_cast<int>(m.size()) && m[r][col] == 0) ++r;
            if (r == static_cast<int>(m.size())) continue;
            std::swap(m[r], m[rank]);
            int f = inverse(m[rank][col]);
            for (int& v : m[rank]) v = mul(v, f);
            for (int o = 0; o < static_cast<int>(m.size()); ++o) {
                if (o == rank || m[o][col] == 0) continue;
                int g = m[o][col];
                for (int j = 0; j <= len; ++j) m[o][j] = sub(m[o][j], mul(g, m[rank][j]));
            }
            pivot.push_back(col);
            ++rank;
        }
        bool solvable = true;
        for (int r = rank; r < static_cast<int>(m.size()); ++r) solvable = solvable && m[r][len] == 0;
        if (!solvable) continue;
        Poly c(len, 0);
        for (int r = 0; r < rank; ++r) c[pivot[r]] = m[r][len];
        std::cout << len << ' ';
        print_poly(c);
        return 0;
    }
}
