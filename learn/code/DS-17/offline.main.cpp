#include <iostream>
#include "twod.hpp"
int main() {
    int q;
    std::cin >> q;
    struct Op { int op; long long a, b, c, d; };
    std::vector<Op> ops(q);
    std::vector<std::pair<long long, long long>> points;
    for (auto& o : ops) {
        std::cin >> o.op >> o.a >> o.b >> o.c;
        if (o.op == 2) std::cin >> o.d;
        else points.push_back({o.a, o.b});
    }
    OfflineBit2 tree(points);                    // all insert positions are known now
    for (auto o : ops) {
        if (o.op == 1) tree.add(o.a, o.b, o.c);
        else std::cout << tree.sum(o.a, o.b, o.c, o.d) << '\n';
    }
}
