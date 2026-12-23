#include "proto.hpp"
#include "min_count.hpp"
// 1 add, 2 minimum and count.
int main() {
    Input in;
    MinCountTree t(in.a);
    for (auto o : in.q) {
        if (o.type == 1) t.add(o.l, o.r, o.x);
        else { Best b = t.query(o.l, o.r); std::cout << b.low << ' ' << b.count << '\n'; }
    }
}
