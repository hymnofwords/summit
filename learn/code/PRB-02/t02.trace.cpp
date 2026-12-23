#include <cstdio>
#include <map>
#include "distinct.hpp"
int main() {
    std::vector<int> a{4, 7, 4, 4, 7};
    long long n = 5, total = 0;
    std::map<int, long long> last;
    std::printf("| i | a[i] | Last copy before | Left ends | Right ends | Subarrays credited | Running total |\n|---:|---:|---:|---:|---:|---:|---:|\n");
    for (long long i = 0; i < n; ++i) {
        long long prev = last.count(a[i]) ? last[a[i]] : -1;
        total += (i - prev) * (n - i);
        std::printf("| %lld | %d | %lld | %lld | %lld | %lld | %lld |\n", i, a[i], prev, i - prev, n - i, (i - prev) * (n - i), total);
        last[a[i]] = i;
    }
    std::printf("\nsum_distinct returns %lld. There are %lld subarrays, so the average number of different values is %lld/%lld.\n",
                sum_distinct(a), n * (n + 1) / 2, total, n * (n + 1) / 2);
}
