// First clash, teaching version: binary search for the shortest prefix of the requirements that contains a cycle.
// Input: n m, then m lines a b (task a must be finished before task b), in the order the requirements were announced.
// Output: the smallest i such that the first i requirements contain a cycle, or -1 if all m are consistent.
#include <iostream>
#include <vector>
// [region solve]
struct Rule { int a, b; };

// Does the prefix of the first k rules allow an order? Kahn's algorithm on that prefix.
bool consistent(int n, const std::vector<Rule>& rules, int k) {
    std::vector<std::vector<int>> after(n + 1);
    std::vector<int> waiting(n + 1, 0);
    for (int i = 0; i < k; ++i) {
        after[rules[i].a].push_back(rules[i].b);
        ++waiting[rules[i].b];
    }
    std::vector<int> ready;
    for (int v = 1; v <= n; ++v)
        if (waiting[v] == 0) ready.push_back(v);
    for (size_t i = 0; i < ready.size(); ++i)
        for (int v : after[ready[i]])
            if (--waiting[v] == 0) ready.push_back(v);
    return (int)ready.size() == n;
}

int firstClash(int n, const std::vector<Rule>& rules) {
    int m = rules.size();
    if (consistent(n, rules, m)) return -1;
    int lo = 1, hi = m;                                     // consistent(lo - 1) is true, consistent(hi) is false
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (consistent(n, rules, mid)) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Rule> rules(m);
    for (Rule& r : rules) std::cin >> r.a >> r.b;
    std::cout << firstClash(n, rules) << "\n";
}
