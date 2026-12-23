#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int q;
    std::cin >> q;
    std::vector<long long> v;
    while (q--) {
        int c, a;
        std::cin >> c >> a;
        if (c == 1) {
            long long x;
            std::cin >> x;
            v.insert(v.begin() + a, x);
            continue;
        }
        int b;
        std::cin >> b;
        auto first = v.begin() + a, last = v.begin() + b + 1;
        if (c == 2) v.erase(first, last);
        else if (c == 3) std::reverse(first, last);
        else if (c == 4) {
            long long d;
            std::cin >> d;
            for (auto it = first; it != last; ++it) *it += d;
        } else std::cout << std::accumulate(first, last, 0LL) << ' ' << *std::min_element(first, last) << '\n';
    }
    std::cout << v.size() << '\n';
}
