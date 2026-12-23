#include <algorithm>
#include <cstdio>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int n, lo, hi;
    std::cin >> n >> lo >> hi;
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    long long total = 0, perms = 0;
    do {
        std::vector<bool> seen(n, false);
        for (int s = 0; s < n; ++s) {
            int length = 0;
            for (int x = s; !seen[x]; x = p[x]) {
                seen[x] = true;
                ++length;
            }
            total += length > 0 && lo <= length && length <= hi;
        }
        ++perms;
    } while (std::next_permutation(p.begin(), p.end()));
    std::printf("%.9f\n", static_cast<double>(total) / static_cast<double>(perms));
}
