#include <iostream>
#include <string>
// Numbers in [0, n] that do not contain "13".
static long long memo[20][2];
static std::string lim;
static long long go(int pos, bool after1, bool tight) {
    if (pos == (int)lim.size()) return 1;
    if (!tight && memo[pos][after1]) return memo[pos][after1] - 1;
    int top = tight ? lim[pos] - '0' : 9;
    long long total = 0;
    for (int d = 0; d <= top; ++d) {
        if (after1 && d == 3) continue;
        total += go(pos + 1, d == 1, tight && d == top);
    }
    if (!tight) memo[pos][after1] = total + 1;
    return total;
}
static long long upto(long long n) {
    if (n < 0) return 0;
    lim = std::to_string(n);
    for (auto& row : memo) row[0] = row[1] = 0;
    return go(0, false, true);
}
int main() {
    long long a, b;
    std::cin >> a >> b;
    std::cout << upto(b) - upto(a - 1) << '\n';
}
