#include <iostream>
#include <string>
#include <vector>
#include "str3.hpp"

int main() {
    std::string p;
    int r;
    std::cin >> p >> r;
    auto go = build_automaton(p);
    std::vector<Block> piece;
    for (int i = 0; i < r; ++i) {
        char kind;
        std::cin >> kind;
        if (kind == 'L') {
            char ch;
            std::cin >> ch;
            piece.push_back(one_letter(go, ch));
        } else {
            int a, b;
            std::cin >> a >> b;
            piece.push_back(join(piece[a - 1], piece[b - 1], 1000000007));
        }
    }
    std::cout << piece.back().hits[0] << "\n";
}
