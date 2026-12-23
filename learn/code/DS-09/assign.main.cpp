#include "proto.hpp"
#include "assign_add.hpp"
// 1 assign, 2 add, 3 sum, 4 minimum.
int main() {
    Input in;
    AssignAddTree t(in.a);
    for (auto o : in.q) {
        if (o.type == 1) t.assign(o.l, o.r, o.x);
        else if (o.type == 2) t.add(o.l, o.r, o.x);
        else if (o.type == 3) std::cout << t.sum(o.l, o.r) << '\n';
        else std::cout << t.minimum(o.l, o.r) << '\n';
    }
}
