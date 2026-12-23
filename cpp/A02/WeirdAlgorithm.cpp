#include <iostream>
#include <vector>

using i64 = long long;

std::vector<i64> weird_trace(i64 n) {
    std::vector<i64> out;
    if (n <= 0) return out;
    while (n != 1) {
        out.push_back(n);
        if (n % 2 == 0) n /= 2;
        else n = 3 * n + 1;
    }
    out.push_back(1);
    return out;
}

std::vector<i64> weird_trace_limited(i64 n, int max_steps) {
    std::vector<i64> out;
    if (n <= 0 || max_steps < 0) return out;
    out.push_back(n);
    for (int step = 0; step < max_steps && n != 1; ++step) {
        if (n % 2 == 0) n /= 2;
        else n = 3 * n + 1;
        out.push_back(n);
    }
    return out;
}

#ifndef SUMMIT_TEST
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    i64 n = 0;
    if (!(std::cin >> n)) return 0;
    auto seq = weird_trace(n);
    for (std::size_t i = 0; i < seq.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << seq[i];
    }
    std::cout << '\n';
    return 0;
}
#endif
