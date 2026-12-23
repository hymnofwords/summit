#include "kth.hpp"
#include "trace.hpp"
int main() {
    XorBasis basis;
    for (std::uint64_t x : {22, 9, 31, 20, 11}) basis.insert(x);
    std::printf("Before cleaning: ");
    for (auto v : basis.pivot)
        if (v) std::printf("%s ", bits(v, 5).c_str());
    auto rows = reduced_basis(basis);
    std::printf("\n\nAfter cleaning: ");
    for (auto v : rows) std::printf("%s ", bits(v, 5).c_str());
    std::printf("\n\n| k | k in binary | Rows used | Value |\n|---:|---|---|---:|\n");
    for (std::uint64_t k = 0; k < (1ULL << rows.size()); ++k) {
        std::string used;
        for (std::size_t i = 0; i < rows.size(); ++i)
            if ((k >> i) & 1) used += (used.empty() ? "" : " ^ ") + std::to_string(rows[i]);
        std::printf("| %llu | %s | %s | %llu |\n", static_cast<unsigned long long>(k), bits(k, 3).c_str(),
                    used.empty() ? "none" : used.c_str(), static_cast<unsigned long long>(kth_smallest(rows, k)));
    }
    std::printf("\ncount_below(rows, 12) = %llu\n", static_cast<unsigned long long>(count_below(rows, 12)));
}
