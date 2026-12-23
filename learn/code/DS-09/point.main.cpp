#include "proto.hpp"
#include "lazy_point.hpp"
// 1 add, 2 read element l.
int main() {
    Input in;
    RangeAddPoint t(in.a);
    for (auto o : in.q) {
        if (o.type == 1) t.add(o.l, o.r, o.x);
        else std::cout << t.get(o.l) << '\n';
    }
}
