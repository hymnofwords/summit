#pragma once
#include <algorithm>
#include <climits>
#include <iterator>
#include <vector>

// [region build]
struct MergeSortTree {
    int size = 1;
    std::vector<std::vector<int>> node;        // node[k] = its range's values, sorted
    std::vector<std::vector<long long>> sum;   // sum[k][i] = total of the i smallest there

    explicit MergeSortTree(const std::vector<int>& a) {
        while (size < static_cast<int>(a.size())) size *= 2;
        node.resize(2 * size);
        sum.resize(2 * size);
        for (std::size_t i = 0; i < a.size(); ++i) node[size + i] = {a[i]};
        for (int k = size - 1; k >= 1; --k)
            std::merge(node[2 * k].begin(), node[2 * k].end(), node[2 * k + 1].begin(),
                       node[2 * k + 1].end(), std::back_inserter(node[k]));
        for (int k = 1; k < 2 * size; ++k) {
            sum[k] = {0};
            for (int v : node[k]) sum[k].push_back(sum[k].back() + v);
        }
    }
// [endregion]
// [region query]
    template <class F>
    void cover(int l, int r, F use) const {    // call use(k) on the nodes that tile [l, r]
        for (int a = size + l, b = size + r + 1; a < b; a /= 2, b /= 2) {
            if (a % 2 == 1) use(a++);
            if (b % 2 == 1) use(--b);
        }
    }
    int countAtMost(int l, int r, int x) const {
        int total = 0;
        cover(l, r, [&](int k) {
            total += static_cast<int>(std::upper_bound(node[k].begin(), node[k].end(), x) - node[k].begin());
        });
        return total;
    }
    long long sumAtMost(int l, int r, int x) const {
        long long total = 0;
        cover(l, r, [&](int k) {
            auto take = std::upper_bound(node[k].begin(), node[k].end(), x) - node[k].begin();
            total += sum[k][take];
        });
        return total;
    }
    int smallestAtLeast(int l, int r, int x) const {   // INT_MAX when there is none
        int best = INT_MAX;
        cover(l, r, [&](int k) {
            auto it = std::lower_bound(node[k].begin(), node[k].end(), x);
            if (it != node[k].end()) best = std::min(best, *it);
        });
        return best;
    }
// [endregion]
// [region kth]
    int kth(int l, int r, int k) const {       // k-th smallest in [l, r], 1 <= k <= r - l + 1
        const std::vector<int>& all = node[1]; // every value of the array, sorted
        int lo = 0, hi = static_cast<int>(all.size()) - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (countAtMost(l, r, all[mid]) >= k) hi = mid;
            else lo = mid + 1;
        }
        return all[lo];
    }
};
// [endregion]
