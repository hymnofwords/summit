#include <algorithm>
#include <iostream>
#include <vector>
#include "str3.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, len;
    std::cin >> n >> len;
    std::vector<int> prefix(n + 1, 0);
    XorTrie t;
    t.add(prefix[0]);
    int answer = 0;
    for (int r = 1; r <= n; ++r) {
        int x;
        std::cin >> x;
        prefix[r] = prefix[r - 1] ^ x;
        if (r - len - 1 >= 0) t.add(prefix[r - len - 1], -1);   // too far left now
        answer = std::max(answer, t.best(prefix[r]));
        t.add(prefix[r]);
    }
    std::cout << answer << "\n";
}
