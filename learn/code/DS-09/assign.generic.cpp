#include "proto.hpp"
#include "generic.hpp"
int main() {
    Input in;
    std::vector<AssignAddPolicy::S> leaves;
    for (long long x : in.a) leaves.push_back(AssignAddPolicy::leaf(x));
    LazyTree<AssignAddPolicy> g(leaves);
    for (auto o : in.q) {
        if (o.type == 1) g.apply(o.l, o.r, {true, o.x, 0});
        else if (o.type == 2) g.apply(o.l, o.r, {false, 0, o.x});
        else if (o.type == 3) std::cout << g.prod(o.l, o.r).sum << '\n';
        else std::cout << g.prod(o.l, o.r).low << '\n';
    }
}
