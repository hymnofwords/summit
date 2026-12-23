#include <iostream>
#include <utility>
#include <vector>
int main() {
    int cap, q;
    std::cin >> cap >> q;
    std::vector<std::pair<int, long long>> items;
    std::vector<bool> alive;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int w;
            long long v;
            std::cin >> w >> v;
            items.push_back({w, v});
            alive.push_back(true);
        } else if (type == 2) {
            int id;
            std::cin >> id;
            alive[static_cast<std::size_t>(id)] = false;
        } else {
            int c;
            std::cin >> c;
            // try every subset of the living items
            std::vector<std::pair<long long, long long>> sets{{0, 0}};
            for (std::size_t i = 0; i < items.size(); ++i) {
                if (!alive[i]) continue;
                const std::size_t before = sets.size();
                for (std::size_t k = 0; k < before; ++k)
                    sets.push_back({sets[k].first + items[i].first, sets[k].second + items[i].second});
            }
            long long best = 0;
            for (auto [w, v] : sets)
                if (w <= c && v > best) best = v;
            std::cout << best << '\n';
        }
    }
}
