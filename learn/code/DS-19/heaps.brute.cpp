#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int k, q;
    std::cin >> k >> q;
    std::vector<std::vector<long long>> heap(static_cast<std::size_t>(k));
    while (q--) {
        int type, h;
        std::cin >> type >> h;
        auto& v = heap[static_cast<std::size_t>(h)];
        if (type == 1) { long long x; std::cin >> x; v.push_back(x); }
        else if (type == 3) {
            int g;
            std::cin >> g;
            if (g != h) {
                auto& w = heap[static_cast<std::size_t>(g)];
                v.insert(v.end(), w.begin(), w.end());
                w.clear();
            }
        } else if (type == 4) {
            long long d;
            std::cin >> d;
            for (auto& x : v) x += d;
        } else {
            auto it = std::min_element(v.begin(), v.end());
            std::cout << (v.empty() ? -1 : *it) << '\n';
            if (type == 2 && !v.empty()) v.erase(it);
        }
    }
}
