#pragma once
#include <vector>
// [region contest]
// vector<int> idom = dominators(out, root);   0-based; idom[root] == root, -1 = unreachable.
inline std::vector<int> dominators(const std::vector<std::vector<int>>& out, int root) {
    int n = int(out.size()), k = 0;
    std::vector<int> num(n), ver(n + 1), par(n + 1), sem(n + 1), best(n + 1), up(n + 1), dom(n + 1);
    std::vector<std::vector<int>> in(n + 1), bucket(n + 1);
    std::vector<int> st, at(n);
    auto visit = [&](int v, int p) {
        num[v] = ++k;
        ver[k] = v, par[k] = p, sem[k] = best[k] = k;
        st.push_back(v);
    };
    visit(root, 0);
    while (!st.empty()) {  // DFS without recursion
        int v = st.back();
        if (at[v] == int(out[v].size())) { st.pop_back(); continue; }
        int to = out[v][at[v]++];
        if (!num[to]) visit(to, num[v]);
        in[num[to]].push_back(num[v]);
    }
    std::vector<int> path;
    auto eval = [&](int v) {
        if (!up[v]) return v;
        path.clear();
        for (int x = v; up[up[x]]; x = up[x]) path.push_back(x);
        for (int i = int(path.size()) - 1; i >= 0; --i) {
            int x = path[i], a = up[x];
            if (sem[best[a]] < sem[best[x]]) best[x] = best[a];
            up[x] = up[a];
        }
        return best[v];
    };
    for (int w = k; w >= 2; --w) {
        for (int v : in[w]) {
            int s = sem[eval(v)];
            if (s < sem[w]) sem[w] = s;
        }
        bucket[sem[w]].push_back(w);
        up[w] = par[w];
        for (int v : bucket[par[w]]) {
            int u = eval(v);
            dom[v] = sem[u] < sem[v] ? u : par[w];
        }
        bucket[par[w]].clear();
    }
    std::vector<int> idom(n, -1);
    idom[root] = root;
    for (int w = 2; w <= k; ++w) {
        if (dom[w] != sem[w]) dom[w] = dom[dom[w]];
        idom[ver[w]] = ver[dom[w]];
    }
    return idom;
}
// [endregion]

// [region sizes]
// size[v] = number of vertices in v's dominator subtree (0 if unreachable).
inline std::vector<int> subtree_sizes(const std::vector<int>& idom, int root) {
    int n = int(idom.size());
    std::vector<std::vector<int>> child(n);
    for (int v = 0; v < n; ++v)
        if (v != root && idom[v] >= 0) child[idom[v]].push_back(v);
    std::vector<int> order{root}, size(n, 0);
    for (int i = 0; i < int(order.size()); ++i)
        for (int c : child[order[i]]) order.push_back(c);
    for (int i = int(order.size()) - 1; i >= 0; --i) {
        int v = order[i];
        size[v] += 1;
        if (v != root) size[idom[v]] += size[v];
    }
    return size;
}
// [endregion]
