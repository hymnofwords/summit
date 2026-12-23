#include <iostream>
#include "treap.hpp"
// Input: q lines "c x": 1 insert, 2 erase, 3 contains, 4 rank, 5 k-th (x is k, 0-based).
int main() {
    int q;
    std::cin >> q;
    Treap s;
    while (q--) {
        int c, x;
        std::cin >> c >> x;
        if (c == 1) std::cout << s.insert(x) << '\n';
        else if (c == 2) std::cout << s.erase(x) << '\n';
        else if (c == 3) std::cout << s.contains(x) << '\n';
        else if (c == 4) std::cout << s.rank(x) << '\n';
        else if (x < s.size()) std::cout << s.kth(x) << '\n';
        else std::cout << "none\n";
    }
}
