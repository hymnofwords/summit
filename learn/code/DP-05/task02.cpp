#include <iostream>
#include <string>
// Times digit want is written on pages 1..n.
struct T { long long numbers = 0, hits = 0; };
static std::string lim;
static int want;
static T memo[20];
static bool done[20];
static T go(int pos, bool tight, bool started) {
    if (pos == (int)lim.size()) return {started ? 1 : 0, 0};  // page 0 does not exist
    if (!tight && started && done[pos]) return memo[pos];
    int top = tight ? lim[pos] - '0' : 9;
    T all;
    for (int d = 0; d <= top; ++d) {
        bool now = started || d != 0;
        T rest = go(pos + 1, tight && d == top, now);
        all.numbers += rest.numbers;
        all.hits += rest.hits + (now && d == want ? rest.numbers : 0);
    }
    if (!tight && started) { memo[pos] = all; done[pos] = true; }
    return all;
}
static long long upto(long long n) {
    if (n <= 0) return 0;
    lim = std::to_string(n);
    for (bool& d : done) d = false;
    return go(0, true, false).hits;
}
int main() {
    long long a, b;
    std::cin >> a >> b >> want;
    std::cout << upto(b) - upto(a - 1) << '\n';
}
