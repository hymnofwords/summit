#include <iostream>
int main() {
    long long m, rounds;
    std::cin >> m >> rounds;
    long long width = 0;
    while ((1LL << width) < m) ++width;
    long long size = 1LL << width, reject = size - m;
    // a value ends at round i after i rejections; later bits are free
    long long each = 0, rejected = 1;
    for (long long i = 0; i < rounds; ++i) {
        long long rest = 1;
        for (long long j = i + 1; j < rounds; ++j) rest *= size;
        each += rejected * rest;
        rejected *= reject;
    }
    for (long long v = 0; v < m; ++v) std::cout << each << ' ';
    std::cout << rejected << '\n';
}
