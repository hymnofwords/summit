// Prints the layout, the two window bitsets and their AND for the small example.
#include <iostream>
#include <string>
#include "pairs.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> log(n);
    for (int& x : log) std::cin >> x;
    Question a;
    std::cin >> a.l1 >> a.r1 >> a.l2 >> a.r2;
    Layout plan = layout(log);
    auto show = [&](const std::vector<Word>& bits) {
        std::string out;
        for (std::size_t v = 0; v + 1 < plan.start.size(); ++v) {
            if (v) out += ' ';
            for (int p = plan.start[v]; p < plan.start[v + 1]; ++p) out += bits[p / 64] >> (p % 64) & 1 ? '1' : '0';
        }
        return "`" + out + "`";
    };
    Window one(plan), two(plan);
    for (int i = a.l1 - 1; i < a.r1; ++i) one.add(i);
    for (int i = a.l2 - 1; i < a.r2; ++i) two.add(i);
    std::cout << "| Kind | Copies in the whole log | Positions owned | In window 1 | In window 2 | Pairs |\n|---|---|---|---|---|---|\n";
    for (std::size_t v = 0; v + 1 < plan.start.size(); ++v)
        std::cout << "| " << v + 1 << " | " << plan.start[v + 1] - plan.start[v] << " | " << plan.start[v] << " to "
                  << plan.start[v + 1] - 1 << " | " << one.copies[v] << " | " << two.copies[v] << " | "
                  << std::min(one.copies[v], two.copies[v]) << " |\n";
    std::vector<Word> both = one.bits;
    int total = 0;
    for (std::size_t w = 0; w < both.size(); ++w) both[w] &= two.bits[w], total += std::popcount(both[w]);
    std::cout << "\n| Bitset (position 0 on the left, a space between kinds) | Value |\n|---|---|\n";
    std::cout << "| window 1 | " << show(one.bits) << " |\n| window 2 | " << show(two.bits) << " |\n";
    std::cout << "| window 1 AND window 2 | " << show(both) << " |\n| ones in the AND | " << total << " |\n";
}
