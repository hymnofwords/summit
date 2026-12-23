#include "proto.hpp"
#include "acl_demo.hpp"
// Costs are shifted to be non-negative. 1 add |x|, 2 days affordable from l with budget |x|*3.
int main() {
    Input in;
    for (auto& v : in.a) v = v < 0 ? -v : v;
    AclSumTree t = make_tree(in.a);
    for (auto o : in.q) {
        long long x = o.x < 0 ? -o.x : o.x;
        if (o.type == 1) t.apply(o.l, o.r + 1, x);
        else std::cout << days_affordable(t, o.l, 3 * x) << '\n';
    }
}
