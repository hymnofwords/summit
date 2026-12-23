#include <iostream>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> row(n), col(m);
    for (int& x : row) std::cin >> x;
    for (int& x : col) std::cin >> x;
    long long count = 0;
    for (long long mask = 0; mask < (1LL << (n * m)); ++mask) {
        bool good = true;
        for (int i = 0; i < n && good; ++i) {
            int p = 1;
            for (int j = 0; j < m; ++j) p *= (mask >> (i * m + j) & 1) ? -1 : 1;
            good = p == row[i];
        }
        for (int j = 0; j < m && good; ++j) {
            int p = 1;
            for (int i = 0; i < n; ++i) p *= (mask >> (i * m + j) & 1) ? -1 : 1;
            good = p == col[j];
        }
        count += good;
    }
    std::cout << count << '\n';
}
