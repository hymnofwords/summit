#include "proto.hpp"
int main() {
    Input in;
    for (auto o : in.q) {
        if (o.type == 1) for (int i = o.l; i <= o.r; ++i) in.a[i] += o.x + o.y * (i - o.l);
        else {
            long long sum = 0;
            for (int i = o.l; i <= o.r; ++i) sum += in.a[i];
            std::cout << sum << '\n';
        }
    }
}
