#include <cstdio>
#include "kinetic.hpp"
int main() {
    KineticMax t({{1, 20}, {4, 2}, {2, 12}, {0, 25}});
    std::printf("| Time | Highest line at the root | Its value | Next time something changes hands | Inner nodes rebuilt so far |\n|---:|---|---:|---:|---:|\n");
    for (long long now : {0, 3, 6, 7, 9}) {
        t.advance(now);
        auto top = t.t[1].top;
        std::printf("| %lld | %lldx + %lld | %lld | ", now, top.a, top.b, top.a * now + top.b);
        if (t.t[1].melt == KineticMax::NEVER) std::printf("never");
        else std::printf("%lld", t.t[1].melt);
        std::printf(" | %lld |\n", t.rebuilt);
    }
}
