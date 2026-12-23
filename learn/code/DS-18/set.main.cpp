#include <iostream>
#include "splay.hpp"
// Input: q, then "1 x" add, "2 x" remove one copy, "3 x" count smaller, "4 k" k-th from 0, "5 k" sum of k smallest.
int main() {
    int q;
    std::cin >> q;
    SplaySet bag;
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        if (type == 1) bag.insert(x);
        else if (type == 2) std::cout << bag.erase(x) << '\n';
        else if (type == 3) std::cout << bag.count_less(x) << '\n';
        else if (x < 0 || x > bag.size() || (type == 4 && x == bag.size())) std::cout << "none\n";
        else if (type == 4) std::cout << bag.kth(x) << '\n';
        else std::cout << bag.sum_smallest(x) << '\n';
    }
    std::cout << bag.size() << '\n';
}
