#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>
#include <vector>
int main() {
    // cut the line at every endpoint; each piece is painted as one
    int q;
    std::cin >> q;
    struct Op { int op; long long l, r; };
    std::vector<Op> ops(q);
    std::set<long long> cuts;
    for (auto& o : ops) {
        std::cin >> o.op >> o.l >> o.r;
        cuts.insert(o.l);
        cuts.insert(o.r + 1);
    }
    std::vector<long long> x(cuts.begin(), cuts.end());
    std::vector<int> on(x.size(), 0);
    for (auto o : ops) {
        long long total = 0;
        for (size_t i = 0; i + 1 < x.size(); ++i) {
            if (x[i] < o.l || x[i] > o.r) continue;
            if (o.op == 6) total += on[i] * (x[i + 1] - x[i]);
            else on[i] = o.op == 4;
        }
        if (o.op == 6) std::cout << total << '\n';
    }
}
