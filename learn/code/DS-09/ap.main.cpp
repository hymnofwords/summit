#include "proto.hpp"
#include "progression.hpp"
// 1 add progression (x first, y step), 2 sum.
int main() {
    Input in;
    ProgressionTree t(in.a);
    for (auto o : in.q) {
        if (o.type == 1) t.add(o.l, o.r, o.x, o.y);
        else std::cout << t.query(o.l, o.r) << '\n';
    }
}
