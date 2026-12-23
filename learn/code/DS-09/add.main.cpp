#include "proto.hpp"
#include "lazy_sum.hpp"
#include "lazy_min.hpp"
// 1 add, 2 sum, 3 minimum.
int main() {
    Input in;
    RangeAddSum s(in.a);
    RangeAddMin m(in.a);
    for (auto o : in.q) {
        if (o.type == 1) { s.add(o.l, o.r, o.x); m.add(o.l, o.r, o.x); }
        else if (o.type == 2) std::cout << s.query(o.l, o.r) << '\n';
        else std::cout << m.query(o.l, o.r) << '\n';
    }
}
