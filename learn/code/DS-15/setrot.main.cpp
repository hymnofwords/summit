#include <iostream>
#include <set>
#include "rot.hpp"
#include "treap.hpp"
// Same protocol; inserts and erases go through the rotating treap.
int main() {
    int q;
    std::cin >> q;
    RotTreap s;
    Treap other;
    while (q--) {
        int c, x;
        std::cin >> c >> x;
        bool there = other.contains(x);
        if (c == 1) {
            std::cout << !there << '\n';
            s.insert(x);
            other.insert(x);
        } else if (c == 2) {
            std::cout << there << '\n';
            s.erase(x);
            other.erase(x);
        } else if (c == 3) {
            std::cout << there << '\n';
        } else if (c == 4) {
            std::cout << s.rank(x) << '\n';
        } else if (x < s.size()) {
            std::cout << other.kth(x) << '\n';
        } else {
            std::cout << "none\n";
        }
        if (s.size() != other.size()) std::cout << "SIZE MISMATCH\n";
    }
}
