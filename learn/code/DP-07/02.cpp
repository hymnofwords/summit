// Choose lanterns in order; each chosen height must be >= the previous one and rise by at most D.
// Print the largest total brightness.
#include <algorithm>
#include <iostream>
#include <vector>

// [region tree]
struct MaxTree {
    int size = 1;
    std::vector<long long> node;                       // node[k]: best chain ending at a height in k's block
    explicit MaxTree(int n) {
        while (size < n) size *= 2;
        node.assign(2 * size, 0);                      // 0 = "no chain here"
    }
    void raise(int i, long long value) {               // keep the larger of the old and new value
        for (int k = size + i; k >= 1; k /= 2) node[k] = std::max(node[k], value);
    }
    long long best(int l, int r) const {               // largest value on [l, r), 0 if empty
        long long result = 0;
        for (l += size, r += size; l < r; l /= 2, r /= 2) {
            if (l % 2) result = std::max(result, node[l++]);
            if (r % 2) result = std::max(result, node[--r]);
        }
        return result;
    }
};
// [endregion]

// [region main]
int main() {
    int n;
    long long rise;
    std::cin >> n >> rise;
    std::vector<long long> height(n), light(n);
    for (int i = 0; i < n; ++i) std::cin >> height[i] >> light[i];

    std::vector<long long> sorted = height;            // every height that will ever appear
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());

    MaxTree tree(static_cast<int>(sorted.size()));
    long long answer = 0;
    for (int i = 0; i < n; ++i) {
        auto from = std::lower_bound(sorted.begin(), sorted.end(), height[i] - rise) - sorted.begin();
        auto at = std::lower_bound(sorted.begin(), sorted.end(), height[i]) - sorted.begin();
        long long chain = light[i] + tree.best(static_cast<int>(from), static_cast<int>(at) + 1);
        tree.raise(static_cast<int>(at), chain);       // ask first, record second
        answer = std::max(answer, chain);
    }
    std::cout << answer << '\n';
}
// [endregion]
