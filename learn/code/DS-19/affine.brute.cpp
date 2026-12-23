#include <iostream>
#include <vector>
int main() {
    const long long P = 998244353;
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> v(static_cast<std::size_t>(n));
    for (auto& x : v) std::cin >> x;
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        long long a = 0, b = 0, out = 0, k = 1;
        if (type == 1) std::cin >> a >> b;
        for (int i = l; i <= r; ++i, ++k) {
            long long& x = v[static_cast<std::size_t>(i)];
            if (type == 1) x = (a * x + b) % P;
            else if (type == 2) out = (out + x) % P;
            else if (type == 3) out = (out + x * x) % P;
            else out = (out + k * x) % P;
        }
        if (type != 1) std::cout << out << '\n';
    }
}
