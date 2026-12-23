#include <cstdio>
#include <iostream>
#include <set>
#include <vector>
int main() {
    int m, k;
    std::cin >> m >> k;
    std::vector<int> marble;
    for (int c = 0; c < m; ++c) {
        int count;
        std::cin >> count;
        for (int i = 0; i < count; ++i) marble.push_back(c);
    }
    int n = static_cast<int>(marble.size());
    long long draws = 0, colours = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        std::set<int> seen;
        int taken = 0;
        for (int i = 0; i < n; ++i)
            if ((mask >> i) & 1) {
                ++taken;
                seen.insert(marble[i]);
            }
        if (taken != k) continue;
        ++draws;
        colours += static_cast<long long>(seen.size());
    }
    std::printf("%.9f\n", static_cast<double>(colours) / static_cast<double>(draws));
}
