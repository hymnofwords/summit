#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include "mod.hpp"
int m;
std::vector<long long> groups;
void split(int item, int used) {
    if (item == m) {
        ++groups[used];
        return;
    }
    for (int g = 0; g <= used; ++g) split(item + 1, std::max(used, g + 1));
}
int main() {
    long long n;
    std::cin >> n >> m;
    long long sum = 0;
    for (long long i = 0; i <= n; ++i) sum = (sum + power(i, m)) % MOD;
    std::cout << sum << '\n';
    groups.assign(m + 1, 0);
    split(0, 0);
    for (long long g : groups) std::cout << g << ' ';
    std::cout << '\n';
    std::vector<int> p(m);
    std::iota(p.begin(), p.end(), 0);
    std::vector<long long> loops(m + 1, 0);
    do {
        std::vector<bool> seen(m, false);
        int count = 0;
        for (int s = 0; s < m; ++s) {
            if (seen[s]) continue;
            ++count;
            for (int i = s; !seen[i]; i = p[i]) seen[i] = true;
        }
        ++loops[count];
    } while (std::next_permutation(p.begin(), p.end()));
    for (long long v : loops) std::cout << v << ' ';
    std::cout << '\n';
    for (long long g : groups) std::cout << g << ' ';
    std::cout << '\n';
}
