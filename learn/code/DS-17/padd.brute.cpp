#include <iostream>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::vector<long long>> ver(1, std::vector<long long>(n));
    for (auto& x : ver[0]) std::cin >> x;
    while (q--) {
        int op, v, l, r;
        std::cin >> op >> v >> l >> r;
        if (op == 1) {
            long long x;
            std::cin >> x;
            auto copy = ver[v];
            for (int i = l; i <= r; ++i) copy[i] += x;
            ver.push_back(copy);
        } else {
            long long s = 0;
            for (int i = l; i <= r; ++i) s += ver[v][i];
            std::cout << s << '\n';
        }
    }
}
