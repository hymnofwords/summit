#include <iostream>
#include <string>
#include <vector>

static void show(const std::vector<int>& v) {
    std::cout << v.size();
    for (int x : v) std::cout << ' ' << x;
    std::cout << '\n';
}

int main() {
    std::string t, p;
    int q;
    std::cin >> t >> p >> q;
    const int n = static_cast<int>(t.size()), m = static_cast<int>(p.size());

    std::vector<int> found;
    for (int i = 0; i + m <= n; ++i)
        if (t.substr(i, m) == p) found.push_back(i);
    for (int method = 0; method < 4; ++method) show(found);

    std::vector<int> pi(n, 0), z(n, 0), border;
    for (int i = 0; i < n; ++i)
        for (int k = 1; k <= i; ++k)
            if (t.substr(0, k) == t.substr(i + 1 - k, k)) pi[i] = k;
    for (int i = 0; i < n; ++i)
        while (i + z[i] < n && t[z[i]] == t[i + z[i]]) ++z[i];
    for (int k = n - 1; k > 0; --k)
        if (t.substr(0, k) == t.substr(n - k)) border.push_back(k);
    show(pi);
    show(z);
    show(border);

    int period = 1;
    for (;; ++period) {
        bool ok = true;
        for (int i = 0; i + period < n; ++i) ok = ok && t[i] == t[i + period];
        if (ok) break;
    }
    int block = 1;
    for (;; ++block) {
        std::string built;
        while (static_cast<int>(built.size()) < n) built += t.substr(0, block);
        if (built == t) break;
    }
    std::cout << period << ' ' << block << '\n';

    while (q--) {
        int a, la, b, lb;
        std::cin >> a >> la >> b >> lb;
        int common = 0;
        while (a + common < n && b + common < n && t[a + common] == t[b + common]) ++common;
        int order = t.substr(a, la).compare(t.substr(b, lb));
        std::cout << common << ' ' << (order < 0 ? -1 : order > 0 ? 1 : 0) << '\n';
    }
}
