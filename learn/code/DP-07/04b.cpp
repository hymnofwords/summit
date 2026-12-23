#include <iostream>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<long long> c(n), w(m);
    for (auto& v : c) std::cin >> v;
    std::vector<int> l(m), r(m);
    for (int i = 0; i < m; ++i) std::cin >> l[i] >> r[i] >> w[i];
    long long best = 1LL << 62;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long total = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) total += c[i];
        for (int j = 0; j < m; ++j) {
            bool guarded = false;
            for (int i = l[j]; i <= r[j]; ++i) if (mask >> (i - 1) & 1) guarded = true;
            if (!guarded) total += w[j];
        }
        if (total < best) best = total;
    }
    std::cout << best << '\n';
}
