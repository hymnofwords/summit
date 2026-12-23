#include <algorithm>
#include "proto.hpp"
#include "acl_demo.hpp"
#include "generic.hpp"
// ACL answers sums; the generic tree answers minima.
int main() {
    Input in;
    AclSumTree s = make_tree(in.a);
    std::vector<AssignAddPolicy::S> leaves;
    for (long long x : in.a) leaves.push_back(AssignAddPolicy::leaf(x));
    LazyTree<AssignAddPolicy> g(leaves);
    for (auto o : in.q) {
        if (o.type == 1) { s.apply(o.l, o.r + 1, o.x); g.apply(o.l, o.r, {false, 0, o.x}); }
        else if (o.type == 2) std::cout << s.prod(o.l, o.r + 1).sum << '\n';
        else std::cout << g.prod(o.l, o.r).low << '\n';
    }
}
