#include "proto.hpp"
int main() {
    Input in;
    for (auto o : in.q) {
        if (o.type == 1) for (int i = o.l; i <= o.r; ++i) in.a[i] += o.x;
        else std::cout << in.a[o.l] << '\n';
    }
}
