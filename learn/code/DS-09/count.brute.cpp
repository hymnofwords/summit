#include <algorithm>
#include "proto.hpp"
int main() {
    Input in;
    for (auto o : in.q) {
        if (o.type == 1) for (int i = o.l; i <= o.r; ++i) in.a[i] += o.x;
        else {
            long long low = *std::min_element(in.a.begin() + o.l, in.a.begin() + o.r + 1);
            std::cout << low << ' ' << std::count(in.a.begin() + o.l, in.a.begin() + o.r + 1, low) << '\n';
        }
    }
}
