// Seats as a 0/1 string (1 = free). "1 i" flips seat i. "2 l r" prints the longest free block in [l, r].
#include <iostream>
#include <string>
#include "cards.hpp"

// [region main]
int main() {
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    std::vector<Run> leaves;
    for (char ch : s) leaves.push_back(Run::seat(ch == '1'));
    CardTree<Run> tree(leaves);
    while (q--) {
        int type, l;
        std::cin >> type >> l;
        if (type == 1) {
            s[l] = s[l] == '1' ? '0' : '1';   // our own copy tells us the new value
            tree.set(l, Run::seat(s[l] == '1'));
        } else {
            int r;
            std::cin >> r;
            std::cout << tree.get(l, r).best << '\n';
        }
    }
}
// [endregion]
