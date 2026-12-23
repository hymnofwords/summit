#pragma once
// [region solve]
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <functional>
#include <utility>

// An ordered multiset with ranks. Each copy gets its own id, so all pairs differ.
struct RankedBag {
    using Item = std::pair<long long, int>;
    using Tree = __gnu_pbds::tree<Item, __gnu_pbds::null_type, std::less<Item>, __gnu_pbds::rb_tree_tag,
                                  __gnu_pbds::tree_order_statistics_node_update>;
    Tree items;
    int next_id = 0;

    int size() const { return static_cast<int>(items.size()); }
    void insert(long long x) { items.insert({x, next_id++}); }
    bool erase_one(long long x) {
        auto it = items.lower_bound({x, -1});  // the oldest copy of x, if any
        if (it == items.end() || it->first != x) return false;
        items.erase(it);
        return true;
    }
    int count_less(long long x) const { return static_cast<int>(items.order_of_key({x, -1})); }
    int count(long long x) const {
        return static_cast<int>(items.order_of_key({x, next_id}) - items.order_of_key({x, -1}));
    }
    long long kth(int k) const { return items.find_by_order(k)->first; }  // 0 <= k < size()
};
// [endregion]
