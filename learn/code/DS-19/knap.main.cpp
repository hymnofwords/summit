#include <iostream>
#include "knap.hpp"
int main() {
    int cap, q;
    std::cin >> cap >> q;
    std::vector<Item> items;
    std::vector<int> born, died, asked;              // times counted in questions
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            Item it{};
            std::cin >> it.weight >> it.value;
            items.push_back(it);
            born.push_back(int(asked.size()));
            died.push_back(-1);
        } else if (type == 2) {
            int id;
            std::cin >> id;
            if (died[static_cast<std::size_t>(id)] < 0) died[static_cast<std::size_t>(id)] = int(asked.size());
        } else {
            int c;
            std::cin >> c;
            asked.push_back(c);
        }
    }
    TimeKnapsack solver(cap, asked);
    for (std::size_t i = 0; i < items.size(); ++i)
        solver.add(born[i], (died[i] < 0 ? int(asked.size()) : died[i]) - 1, items[i]);
    solver.solve();
    for (auto v : solver.answer) std::cout << v << '\n';
}
