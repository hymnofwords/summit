#include <algorithm>
#include "proto.hpp"
int main() {
    Input in;
    for (auto o : in.q) {
        for (int i = o.l; i <= o.r; ++i) {
            if (o.type == 1) in.a[i] = o.x;
            if (o.type == 2) in.a[i] += o.x;
        }
        long long sum = 0, low = in.a[o.l];
        for (int i = o.l; i <= o.r; ++i) { sum += in.a[i]; low = std::min(low, in.a[i]); }
        if (o.type == 3) std::cout << sum << '\n';
        if (o.type == 4) std::cout << low << '\n';
    }
}
