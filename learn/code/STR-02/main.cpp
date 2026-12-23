#include <algorithm>
#include <iostream>
#include "hash.hpp"
#include "strings.hpp"

static void show(const std::vector<int>& v) {
    std::cout << v.size();
    for (int x : v) std::cout << ' ' << x;
    std::cout << '\n';
}

// Input: text, pattern, q, then q lines "a la b lb" (two parts of the text).
int main() {
    std::string t, p;
    int q;
    std::cin >> t >> p >> q;
    const int n = static_cast<int>(t.size()), m = static_cast<int>(p.size());

    PrefixHash ht(t), hp(p);
    std::vector<int> by_hash, by_z, by_auto;
    for (int i = 0; i + m <= n; ++i)
        if (ht.get(i, m) == hp.get(0, m)) by_hash.push_back(i);
    std::vector<int> z = z_function(p + '#' + t);
    for (int i = 0; i + m <= n; ++i)
        if (z[m + 1 + i] >= m) by_z.push_back(i);
    auto go = build_automaton(p);
    for (int i = 0, k = 0; i < n; ++i) {
        k = go[k][t[i] - 'a'];
        if (k == m) by_auto.push_back(i - m + 1);
    }
    show(by_hash);
    show(kmp_find(t, p));
    show(by_z);
    show(by_auto);

    show(prefix_function(t));
    show(z_function(t));
    show(borders(t));
    std::cout << smallest_period(t) << ' ' << primitive_block(t) << '\n';
    while (q--) {
        int a, la, b, lb;
        std::cin >> a >> la >> b >> lb;
        std::cout << lcp(ht, a, n, ht, b, n) << ' ' << compare_parts(t, ht, a, la, b, lb) << '\n';
    }
}
