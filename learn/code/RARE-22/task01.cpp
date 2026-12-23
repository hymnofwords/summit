// Positions to change so that window 1 becomes a rearrangement of window 2.
#include <iostream>
#include <vector>
#include "pairs.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::vector<Question> asked(q);
    std::vector<int> length(q);
    for (int i = 0; i < q; ++i) {
        int s, t;
        std::cin >> s >> t >> length[i];
        asked[i] = {s - 1, s + length[i] - 2, t - 1, t + length[i] - 2};
    }
    std::vector<int> common = common_items(a, asked, 8192);
    for (int i = 0; i < q; ++i) std::cout << length[i] - common[i] << '\n';
}
