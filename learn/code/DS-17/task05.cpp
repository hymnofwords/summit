#include <algorithm>
#include <iostream>
#include <vector>
// Median of the values in every subtree, by merging count trees.
struct Node { int left = 0, right = 0, count = 0; };
std::vector<Node> t(1);
int single(int lo, int hi, int x) {
    int k = static_cast<int>(t.size());
    t.push_back({0, 0, 1});
    if (lo < hi) {
        int mid = (lo + hi) / 2;
        if (x <= mid) { int c = single(lo, mid, x); t[k].left = c; }
        else { int c = single(mid + 1, hi, x); t[k].right = c; }
    }
    return k;
}
int merge(int a, int b, int lo, int hi) {
    if (!a) return b;
    if (!b) return a;
    t[a].count += t[b].count;
    if (lo < hi) {
        int mid = (lo + hi) / 2;
        t[a].left = merge(t[a].left, t[b].left, lo, mid);
        t[a].right = merge(t[a].right, t[b].right, mid + 1, hi);
    }
    return a;
}
int main() {
    int n;
    std::cin >> n;
    std::vector<int> value(n), values, parent(n, -1), root(n), answer(n);
    for (auto& x : value) std::cin >> x;
    values = value;
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    int size = static_cast<int>(values.size());
    for (int i = 1; i < n; ++i) {
        std::cin >> parent[i];        // parent[i] < i + 1
        --parent[i];
    }
    for (int v = 0; v < n; ++v) {
        int rank = static_cast<int>(std::lower_bound(values.begin(), values.end(), value[v]) - values.begin());
        root[v] = single(0, size - 1, rank);
    }
    for (int v = n - 1; v >= 0; --v) {      // every child has a larger number than its parent
        int need = (t[root[v]].count + 1) / 2, k = root[v], lo = 0, hi = size - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2, onLeft = t[t[k].left].count;
            if (need <= onLeft) { k = t[k].left; hi = mid; }
            else { need -= onLeft; k = t[k].right; lo = mid + 1; }
        }
        answer[v] = values[lo];
        if (v > 0) root[parent[v]] = merge(root[parent[v]], root[v], 0, size - 1);
    }
    for (int v = 0; v < n; ++v) std::cout << answer[v] << (v + 1 < n ? ' ' : '\n');
}
