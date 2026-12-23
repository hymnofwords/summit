#include <cstdio>
#include <map>
#include <random>
#include <vector>
// Two-digit tickets so that the sums can be followed by hand (sums are taken modulo 100).
int main() {
    std::vector<int> a{5, 3, 5, 8, 3, 5};
    std::mt19937 rng(7);
    std::map<int, int> ticket;
    for (int v : a)
        if (!ticket.count(v)) ticket[v] = 10 + static_cast<int>(rng() % 90);
    std::printf("| Value | Ticket |\n|---:|---:|\n");
    for (auto [v, t] : ticket) std::printf("| %d | %d |\n", v, t);
    std::printf("\n| i | a[i] | Ticket | Running sum mod 100 | Running XOR |\n|---:|---:|---:|---:|---:|\n");
    int sum = 0, x = 0;
    std::vector<int> s{0};
    for (int i = 0; i < 6; ++i) {
        sum = (sum + ticket[a[i]]) % 100;
        x ^= ticket[a[i]];
        s.push_back(sum);
        std::printf("| %d | %d | %d | %d | %d |\n", i, a[i], ticket[a[i]], sum, x);
    }
    auto range = [&](int l, int r) { return (s[r + 1] - s[l] + 100) % 100; };
    std::printf("\nRange [0, 2] holds 5 3 5: print %d. Range [2, 4] holds 5 8 3: print %d. Range [4, 5] with range [1, 2]: %d and %d.\n",
                range(0, 2), range(2, 4), range(4, 5), range(1, 2));
}
