// Same lanterns, no limit on the rise: a Fenwick tree of prefix maxima is enough.
#include <algorithm>
#include <iostream>
#include <vector>

// [region fenwick]
struct MaxFenwick {
    std::vector<long long> cell;                       // 1-indexed inside
    explicit MaxFenwick(int n) : cell(n + 1, 0) {}
    void raise(int i, long long value) {               // position i is 0-indexed; values only go up
        for (int k = i + 1; k < static_cast<int>(cell.size()); k += k & -k) cell[k] = std::max(cell[k], value);
    }
    long long best(int count) const {                  // largest among the first count positions
        long long result = 0;
        for (int k = count; k > 0; k -= k & -k) result = std::max(result, cell[k]);
        return result;
    }
};
// [endregion]

int main() {
    int n;
    long long rise;
    std::cin >> n >> rise;                             // rise is read and ignored here
    std::vector<long long> height(n), light(n);
    for (int i = 0; i < n; ++i) std::cin >> height[i] >> light[i];
    std::vector<long long> sorted = height;
    std::sort(sorted.begin(), sorted.end());
    MaxFenwick tree(n);
    long long answer = 0;
    for (int i = 0; i < n; ++i) {
        int at = static_cast<int>(std::lower_bound(sorted.begin(), sorted.end(), height[i]) - sorted.begin());
        long long chain = light[i] + tree.best(at + 1);
        tree.raise(at, chain);
        answer = std::max(answer, chain);
    }
    std::cout << answer << '\n';
}
