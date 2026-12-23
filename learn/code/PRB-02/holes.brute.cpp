#include <algorithm>
#include <cstdio>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n), missing;
    std::vector<bool> used(n + 1, false);
    for (int& x : a) {
        std::cin >> x;
        used[x] = true;
    }
    for (int v = 1; v <= n; ++v)
        if (!used[v]) missing.push_back(v);
    long long total = 0, fills = 0;
    do {
        std::vector<int> b = a;
        int next = 0;
        for (int& x : b)
            if (x == 0) x = missing[next++];
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) total += b[i] > b[j];
        ++fills;
    } while (std::next_permutation(missing.begin(), missing.end()));
    std::printf("%.9f\n", static_cast<double>(total) / static_cast<double>(fills));
}
