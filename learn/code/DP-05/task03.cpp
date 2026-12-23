#include <iostream>
#include <string>
// Numbers in [0, n] with as many even digits as odd digits.
static std::string lim;
static long long memo[20][41];
static bool done[20][41];
static long long go(int pos, int diff, bool tight, bool started) {  // diff = even - odd
    if (pos == (int)lim.size()) return started ? diff == 0 : 0;     // "0" is not balanced
    if (!tight && started && done[pos][diff + 20]) return memo[pos][diff + 20];
    int top = tight ? lim[pos] - '0' : 9;
    long long total = 0;
    for (int d = 0; d <= top; ++d) {
        bool now = started || d != 0;
        int next = now ? diff + (d % 2 == 0 ? 1 : -1) : 0;
        total += go(pos + 1, next, tight && d == top, now);
    }
    if (!tight && started) { memo[pos][diff + 20] = total; done[pos][diff + 20] = true; }
    return total;
}
static long long upto(long long n) {
    if (n < 0) return 0;
    lim = std::to_string(n);
    for (auto& row : done)
        for (bool& d : row) d = false;
    return go(0, 0, true, false);
}
int main() {
    long long a, b;
    std::cin >> a >> b;
    std::cout << upto(b) - upto(a - 1) << '\n';
}
