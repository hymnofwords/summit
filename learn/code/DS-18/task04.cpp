#include <iostream>
#include <vector>
#include "lct.hpp"
// Each bridge arrives with its closing minute, so the longest-lived forest works online.
int main() {
    int n, q;
    std::cin >> n >> q;
    LinkCut f(n + q);
    std::vector<int> a(q + 1), b(q + 1), until(q + 1);
    std::vector<std::vector<int>> closing(q + 2);
    std::vector<char> used(q + 1, 0);
    int groups = n;
    for (int i = 1; i <= q; ++i) {
        for (int j : closing[i]) {
            if (!used[j]) continue;
            f.cut(n + j, a[j]);
            f.cut(n + j, b[j]);
            used[j] = 0;
            ++groups;
        }
        int d;
        std::cin >> a[i] >> b[i] >> d;
        until[i] = i + d;                              // open during minutes i .. i+d-1
        if (until[i] <= q) closing[until[i]].push_back(i);
        if (a[i] != b[i]) {
            f.set_value(n + i, -until[i]);
            int top = f.path(a[i], b[i]);
            int old = top ? f.t[top].best - n : 0;
            if (!top || until[old] < until[i]) {
                if (old) {
                    f.cut(n + old, a[old]);
                    f.cut(n + old, b[old]);
                    used[old] = 0;
                } else {
                    --groups;
                }
                f.link(n + i, a[i]);
                f.link(n + i, b[i]);
                used[i] = 1;
            }
        }
        std::cout << groups << '\n';
    }
}
