#include <iostream>
#include <string>
#include "cards.hpp"
int main() {
    std::string s = "11011101";
    std::vector<Run> leaves;
    for (char ch : s) leaves.push_back(Run::seat(ch == '1'));
    CardTree<Run> t(leaves);
    std::cout << "| Node | Seats | String | len | pre | suf | best |\n|---|---|---|---|---|---|---|\n";
    for (int k = 1; k < 8; ++k) {
        int width = k == 1 ? 8 : k < 4 ? 4 : 2;
        int lo = (k - (k == 1 ? 1 : k < 4 ? 2 : 4)) * width;
        const Run& c = t.node[k];
        std::cout << "| " << k << " | " << lo << "–" << lo + width - 1 << " | " << s.substr(lo, width) << " | "
                  << c.len << " | " << c.pre << " | " << c.suf << " | " << c.best << " |\n";
    }
}
