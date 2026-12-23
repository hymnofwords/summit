#include "proto.hpp"
int main() {
    Input in;
    for (auto o : in.q) {
        if (o.type == 1) for (int i = o.l; i <= o.r; ++i) in.a[i] += o.x;
        else {
            long long sum = 0, squares = 0;
            for (int i = o.l; i <= o.r; ++i) { sum += in.a[i]; squares += in.a[i] * in.a[i]; }
            std::cout << sum << ' ' << squares << '\n';
        }
    }
}
