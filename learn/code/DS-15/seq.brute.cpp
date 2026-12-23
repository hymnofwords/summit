#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> v(n);
    for (auto& x : v) std::cin >> x;
    while (q--) {
        int c, a, b = 0;
        std::cin >> c >> a;
        if (c == 1) {
            long long x;
            std::cin >> x;
            v.insert(v.begin() + a, x);
        } else if (c == 2) {
            v.erase(v.begin() + a);
        } else {
            std::cin >> b;
            auto first = v.begin() + a, last = v.begin() + b + 1;
            if (c == 3) std::reverse(first, last);
            else if (c == 4) std::cout << std::accumulate(first, last, 0LL) << '\n';
            else {
                int pos;
                std::cin >> pos;
                std::vector<long long> block(first, last);
                v.erase(first, last);
                v.insert(v.begin() + pos, block.begin(), block.end());
            }
        }
    }
    for (long long x : v) std::cout << x << ' ';
    std::cout << '\n';
}
