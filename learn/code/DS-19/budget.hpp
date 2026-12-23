#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>

// How many items from shelf positions l..r can you buy with `money`, cheapest first?
struct Budget {
    struct Node { int left = 0, right = 0, count = 0; std::int64_t sum = 0; };
    std::vector<std::int64_t> values;                // distinct prices, sorted
    std::vector<Node> t{Node{}};                     // node 0 is the empty tree
    std::vector<int> root{0};                        // root[i] = tree of the first i items

    explicit Budget(const std::vector<std::int64_t>& price) : values(price) {
        std::sort(values.begin(), values.end());
        values.erase(std::unique(values.begin(), values.end()), values.end());
        for (std::int64_t p : price) {
            const int id = int(std::lower_bound(values.begin(), values.end(), p) - values.begin());
            root.push_back(insert(root.back(), 0, int(values.size()) - 1, id));
        }
    }

    // [region insert]
    int insert(int old, int lo, int hi, int id) {
        const int k = int(t.size());
        const Node copy = t[old];                    // copy before push_back moves memory
        t.push_back(copy);
        t[k].count += 1;
        t[k].sum += values[std::size_t(id)];
        if (lo < hi) {
            const int mid = (lo + hi) / 2;
            if (id <= mid) {
                const int child = insert(t[k].left, lo, mid, id);
                t[k].left = child;                   // t may have moved during the call
            } else {
                const int child = insert(t[k].right, mid + 1, hi, id);
                t[k].right = child;
            }
        }
        return k;
    }
    // [endregion]

    // [region ask]
    int most(int l, int r, std::int64_t money) const {
        int a = root[std::size_t(l)], b = root[std::size_t(r) + 1];
        int lo = 0, hi = int(values.size()) - 1, got = 0;
        while (lo < hi) {
            const int mid = (lo + hi) / 2;
            const std::int64_t cheap = t[t[b].left].sum - t[t[a].left].sum;
            if (cheap <= money) {                    // buy the whole cheap half
                money -= cheap;
                got += t[t[b].left].count - t[t[a].left].count;
                a = t[a].right, b = t[b].right, lo = mid + 1;
            } else {
                a = t[a].left, b = t[b].left, hi = mid;
            }
        }
        const std::int64_t stock = t[b].count - t[a].count;
        return got + int(std::min(stock, money / values[std::size_t(lo)]));
    }
    // [endregion]
};
