#pragma once
#include <algorithm>
#include <utility>
#include <vector>
// [region order]
// Vertices reachable from root in reverse postorder (root first).
inline std::vector<int> reverse_postorder(const std::vector<std::vector<int>>& out, int root) {
    std::vector<int> order;
    std::vector<char> seen(out.size(), 0);
    std::vector<std::pair<int, int>> stack{{root, 0}};
    seen[root] = 1;
    while (!stack.empty()) {
        auto [v, next] = stack.back();
        if (next == int(out[v].size())) {
            order.push_back(v);  // finished
            stack.pop_back();
            continue;
        }
        ++stack.back().second;
        int to = out[v][next];
        if (!seen[to]) seen[to] = 1, stack.push_back({to, 0});
    }
    std::reverse(order.begin(), order.end());
    return order;
}
// [endregion]
// [region iterate]
inline std::vector<int> iterative_dominators(const std::vector<std::vector<int>>& out, int root,
                                             long long* passes = nullptr) {
    int n = int(out.size());
    std::vector<int> order = reverse_postorder(out, root), pos(n, -1), idom(n, -1);
    for (int i = 0; i < int(order.size()); ++i) pos[order[i]] = i;
    std::vector<std::vector<int>> in(n);
    for (int v : order)
        for (int to : out[v]) in[to].push_back(v);
    idom[root] = root;
    auto meet = [&](int a, int b) {  // nearest common ancestor in the current guess tree
        while (a != b) {
            while (pos[a] > pos[b]) a = idom[a];
            while (pos[b] > pos[a]) b = idom[b];
        }
        return a;
    };
    for (bool changed = true; changed;) {
        changed = false;
        if (passes) ++*passes;
        for (int v : order) {
            if (v == root) continue;
            int guess = -1;
            for (int p : in[v])
                if (idom[p] >= 0) guess = guess < 0 ? p : meet(guess, p);  // skip unknown ones
            if (idom[v] != guess) idom[v] = guess, changed = true;
        }
    }
    return idom;
}
// [endregion]
