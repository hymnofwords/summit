#include <algorithm>
#include "proto.hpp"
int main() {
    Input in;
    for (auto o : in.q) {
        long long sum = 0, low = in.a[o.l];
        if (o.type == 1) for (int i = o.l; i <= o.r; ++i) in.a[i] += o.x;
        for (int i = o.l; i <= o.r; ++i) { sum += in.a[i]; low = std::min(low, in.a[i]); }
        if (o.type == 2) std::cout << sum << '\n';
        if (o.type == 3) std::cout << low << '\n';
    }
}
