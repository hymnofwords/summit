// "1 v" insert. "2 v" erase one copy if present. "3 k" k-th smallest or -. "4 k" sum of k smallest or -.
// "5 a b" count of items with a <= value <= b.
#include <iostream>
#include "valtree.hpp"

// [region main]
struct Op { int type, x, y; };

int main() {
    int q;
    std::cin >> q;
    std::vector<Op> ops(q);
    std::vector<int> all;
    for (Op& op : ops) {                  // read everything first: we must know the values
        std::cin >> op.type >> op.x;
        if (op.type == 5) std::cin >> op.y;
        if (op.type == 1) all.push_back(op.x);
    }
    ValueTree tree(all);
    for (const Op& op : ops) {
        if (op.type == 1) tree.change(op.x, 1);
        if (op.type == 2 && tree.copies(op.x) > 0) tree.change(op.x, -1);
        if (op.type == 3) {
            if (op.x < 1 || op.x > tree.cnt[1]) std::cout << "-\n";
            else std::cout << tree.kth(op.x) << '\n';
        }
        if (op.type == 4) {
            if (op.x < 0 || op.x > tree.cnt[1]) std::cout << "-\n";
            else std::cout << tree.sumSmallest(op.x) << '\n';
        }
        if (op.type == 5) std::cout << tree.countBetween(op.x, op.y) << '\n';
    }
}
// [endregion]
