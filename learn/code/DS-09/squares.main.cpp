#include "proto.hpp"
#include "squares.hpp"
// 1 add, 2 sum and sum of squares.
int main() {
    Input in;
    std::vector<SquaresPolicy::S> leaves;
    for (long long x : in.a) leaves.push_back(SquaresPolicy::leaf(x));
    LazyTree<SquaresPolicy> t(leaves);
    for (auto o : in.q) {
        if (o.type == 1) t.apply(o.l, o.r, o.x);
        else { auto s = t.prod(o.l, o.r); std::cout << s.sum << ' ' << s.squares << '\n'; }
    }
}
