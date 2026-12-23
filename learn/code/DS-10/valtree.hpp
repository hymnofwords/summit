#pragma once
#include <algorithm>
#include <vector>

// [region values]
struct ValueTree {
    std::vector<int> value;               // sorted distinct values: rank -> value
    int size = 1;
    std::vector<int> cnt;                 // how many items sit under each node
    std::vector<long long> sum;           // and what they add up to

    explicit ValueTree(std::vector<int> all) : value(std::move(all)) {
        std::sort(value.begin(), value.end());
        value.erase(std::unique(value.begin(), value.end()), value.end());
        while (size < static_cast<int>(value.size())) size *= 2;
        cnt.assign(2 * size, 0);
        sum.assign(2 * size, 0);
    }
    int rank(int v) const {               // how many listed values are below v
        return static_cast<int>(std::lower_bound(value.begin(), value.end(), v) - value.begin());
    }
    void change(int v, int d) {           // d = +1 insert, -1 erase; v must be listed
        for (int k = size + rank(v); k >= 1; k /= 2) {
            cnt[k] += d;
            sum[k] += static_cast<long long>(d) * v;
        }
    }
    int copies(int v) const {
        int r = rank(v);
        if (r == static_cast<int>(value.size()) || value[r] != v) return 0;
        return cnt[size + r];
    }
// [endregion]
// [region ask]
    int countBelowRank(int r) const {     // items whose rank is < r
        if (r >= size) return cnt[1];
        int total = 0;
        for (int k = size + r; k > 1; k /= 2) {
            if (k % 2 == 1) total += cnt[k - 1];   // a right child: its left brother is all below
        }
        return total;
    }
    int countBetween(int lo, int hi) const {   // items with lo <= value <= hi
        if (lo > hi) return 0;
        int high = static_cast<int>(std::upper_bound(value.begin(), value.end(), hi) - value.begin());
        return countBelowRank(high) - countBelowRank(rank(lo));
    }
    int kth(int k) const {                // k-th smallest item, 1 <= k <= cnt[1]
        int node = 1;
        while (node < size) {
            node *= 2;
            if (cnt[node] < k) k -= cnt[node++];
        }
        return value[node - size];
    }
    long long sumSmallest(int k) const {  // total of the k smallest, 0 <= k <= cnt[1]
        if (k == cnt[1]) return sum[1];
        int node = 1;
        long long total = 0;
        while (node < size) {
            node *= 2;
            if (cnt[node] <= k) {         // take the whole left child, carry on to the right
                k -= cnt[node];
                total += sum[node++];
            }
        }
        return total + static_cast<long long>(k) * value[node - size];
    }
};
// [endregion]
