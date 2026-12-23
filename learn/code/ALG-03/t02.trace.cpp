#include <algorithm>
#include "max.hpp"
#include "trace.hpp"
int main() {
    XorBasis basis;
    for (std::uint64_t x : {22, 9, 31, 20, 11}) basis.insert(x);
    for (std::uint64_t start : {0ULL, 5ULL}) {
        std::uint64_t best = start;
        std::printf("Start value %llu (%s):\n\n| Bit | Kept number | Best now | Best XOR kept | Take it? | Best after |\n|---:|---|---|---|---|---:|\n",
                    static_cast<unsigned long long>(start), bits(start, 5).c_str());
        for (int b = 4; b >= 0; --b) {
            std::uint64_t p = basis.pivot[b];
            if (!p) continue;
            std::uint64_t other = best ^ p;
            std::printf("| %d | %s | %s | %s | %s | %llu |\n", b, bits(p, 5).c_str(), bits(best, 5).c_str(), bits(other, 5).c_str(),
                        other > best ? "yes" : "no", static_cast<unsigned long long>(std::max(best, other)));
            best = std::max(best, other);
        }
        std::printf("\nmax_xor returns %llu.\n\n", static_cast<unsigned long long>(max_xor(basis, start)));
    }
}
