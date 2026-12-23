// Seats as 0/1 (1 = free). "1 i" flips seat i. "2 k" prints the first start of k free seats, or -1.
#include <iostream>
#include <string>
#include "walk.hpp"

int main() {
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    std::vector<Run> leaves;
    for (char ch : s) leaves.push_back(Run::seat(ch == '1'));
    CardTree<Run> tree(leaves);
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        if (type == 1) {
            s[x] = s[x] == '1' ? '0' : '1';
            tree.set(x, Run::seat(s[x] == '1'));
        } else {
            std::cout << firstBlock(tree, x) << '\n';
        }
    }
}
