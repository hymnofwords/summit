#include "proto.hpp"
int main() {
    Input in;
    for (auto& v : in.a) v = v < 0 ? -v : v;
    for (auto o : in.q) {
        long long x = o.x < 0 ? -o.x : o.x;
        if (o.type == 1) for (int i = o.l; i <= o.r; ++i) in.a[i] += x;
        else {
            long long left = 3 * x;
            int days = 0;
            for (std::size_t i = o.l; i < in.a.size() && in.a[i] <= left; ++i, ++days) left -= in.a[i];
            std::cout << days << '\n';
        }
    }
}
