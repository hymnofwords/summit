#include <set>
#include "gen.hpp"
int main(int, char** argv) {
    rng.seed(std::atoi(argv[1]));
    bool cons = pick(0, 1);
    int n = pick(1, 12);
    long long x = pick(0, 3) == 0 ? 1000000000000000000LL - pick(0, 100) : pick(-20, 30);
    std::cout << (cons ? "cons " : "any ") << n << ' ' << (cons ? x : (x % 998244353 + 998244353) % 998244353) << '\n';
    if (!cons) {
        std::set<int> used;
        while (static_cast<int>(used.size()) < n) used.insert(pick(0, 40));
        for (int v : used) std::cout << v << ' ';
        std::cout << '\n';
    }
    for (int i = 0; i < n; ++i) std::cout << coeff() << ' ';
    std::cout << '\n';
}
