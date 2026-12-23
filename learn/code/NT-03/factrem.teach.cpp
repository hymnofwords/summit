// Factorial remainders, teaching version.
// Input: M and Q, then Q numbers n (1 <= M <= 10^9, 0 <= n <= 10^6). Output per query: n! mod M.
#include <iostream>
#include <vector>

// [region solve]
// table[i] = i! mod M. Each entry is the previous one times i, reduced at once, so no value ever
// reaches 10^9 * 10^6 = 10^15 before it is cut back. Note 1 % M for 0!: when M = 1 every remainder is 0.
std::vector<long long> factorialTable(int top, long long M) {
    std::vector<long long> table(top + 1);
    table[0] = 1 % M;
    for (int i = 1; i <= top; ++i) table[i] = table[i - 1] * i % M;
    return table;
}
// [endregion]

int main() {
    long long M;
    int q;
    std::cin >> M >> q;
    std::vector<int> n(q);
    int top = 0;
    for (int& x : n) { std::cin >> x; top = std::max(top, x); }
    std::vector<long long> table = factorialTable(top, M);
    for (int x : n) std::cout << table[x] << "\n";
}
