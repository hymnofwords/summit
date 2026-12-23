#include <map>
#include "count.hpp"
#include "trace.hpp"
int main() {
    std::vector<std::uint64_t> a{22, 9, 31, 20, 11};
    std::map<std::uint64_t, int> ways;
    for (int m = 0; m < 32; ++m) {
        std::uint64_t v = 0;
        for (int i = 0; i < 5; ++i)
            if ((m >> i) & 1) v ^= a[i];
        ++ways[v];
    }
    std::printf("| Value | As 5 bits | Subsets that give it |\n|---:|---|---:|\n");
    for (auto [v, w] : ways) std::printf("| %llu | %s | %d |\n", static_cast<unsigned long long>(v), bits(v, 5).c_str(), w);
    SubsetCounts c = count_subsets(a);
    std::printf("\nDistinct values %llu, non-empty %llu, ways each %lld, sum over all 32 subsets %lld.\n",
                static_cast<unsigned long long>(c.distinct_any), static_cast<unsigned long long>(c.distinct_nonempty), c.ways_each, c.sum_of_values);
}
