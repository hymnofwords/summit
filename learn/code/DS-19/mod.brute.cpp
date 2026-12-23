#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> v(static_cast<std::size_t>(n));
    for (auto& x : v) std::cin >> x;
    while (q--) {
        int type, a;
        long long b;
        std::cin >> type >> a >> b;
        if (type == 2) v[static_cast<std::size_t>(a)] = b;
        else if (type == 1) {
            long long m;
            std::cin >> m;
            for (int i = a; i <= b; ++i) v[static_cast<std::size_t>(i)] %= m;
        } else std::cout << std::accumulate(v.begin() + a, v.begin() + b + 1, 0LL) << '\n';
    }
}
