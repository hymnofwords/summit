#include "basis.hpp"
#include "trace.hpp"
int main() {
    XorBasis basis;
    std::printf("| Arrives | As 5 bits | XORs done while cancelling | Left over | Verdict | Kept after |\n|---:|---|---|---|---|---|\n");
    for (std::uint64_t x : {22, 9, 31, 20, 11}) {
        std::uint64_t cur = x;
        std::string steps;
        for (int b = 4; b >= 0; --b)
            if (((cur >> b) & 1) && basis.pivot[b]) {
                cur ^= basis.pivot[b];
                steps += (steps.empty() ? "" : ", ") + std::string("with ") + std::to_string(basis.pivot[b]) + " → " + bits(cur, 5);
            }
        bool kept = basis.insert(x);
        std::string list;
        for (int b = 4; b >= 0; --b)
            if (basis.pivot[b]) list += (list.empty() ? "" : ", ") + std::to_string(basis.pivot[b]);
        std::printf("| %llu | %s | %s | %s | %s | %s |\n", static_cast<unsigned long long>(x), bits(x, 5).c_str(),
                    steps.empty() ? "none" : steps.c_str(), bits(cur, 5).c_str(), kept ? "keep" : "reject", list.c_str());
    }
    std::printf("\nRank %d, so 2^%d = %d different values can be built.\n", basis.rank, basis.rank, 1 << basis.rank);
}
