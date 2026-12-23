#include <iostream>
#include <vector>
#include "lasvegas.hpp"
// Feed the sampler every possible string of `rounds` draws and count where each one ends.
int main() {
    int m, rounds;
    std::cin >> m >> rounds;
    int width = 0;
    while ((1 << width) < m) ++width;
    int total = width * rounds;
    std::vector<long long> ends(m, 0);
    long long unfinished = 0;
    for (long long code = 0; code < (1LL << total); ++code) {
        int used = 0;
        struct OutOfBits {};
        try {
            ++ends[uniform_from_bits(m, [&] {
                if (used == total) throw OutOfBits{};
                return static_cast<int>(code >> (total - 1 - used++) & 1);
            })];
        } catch (OutOfBits) {
            ++unfinished;
        }
    }
    for (long long c : ends) std::cout << c << ' ';
    std::cout << unfinished << '\n';
}
