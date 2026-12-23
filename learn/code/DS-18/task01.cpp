#include <iostream>
#include "splay.hpp"
int main() {
    int q;
    std::cin >> q;
    SplaySet bag;
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        if (type == 1) bag.insert(x);
        else if (type == 2) bag.erase(x);
        else std::cout << (x <= bag.size() ? bag.sum_smallest(x) : -1) << '\n';
    }
}
