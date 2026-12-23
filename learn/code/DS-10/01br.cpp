// A bracket string. "1 i c" sets letter i. "2 l r" prints how many bracket pairs match inside [l, r].
#include <iostream>
#include <string>
#include "cards.hpp"

// [region main]
int main() {
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    std::vector<Brackets> leaves;
    for (char ch : s) leaves.push_back(Brackets::letter(ch));
    CardTree<Brackets> tree(leaves);
    while (q--) {
        int type, l;
        std::cin >> type >> l;
        if (type == 1) {
            char ch;
            std::cin >> ch;
            tree.set(l, Brackets::letter(ch));
        } else {
            int r;
            std::cin >> r;
            Brackets card = tree.get(l, r);
            int length = r - l + 1;
            std::cout << (length - card.open - card.close) / 2 << '\n';
        }
    }
}
// [endregion]
