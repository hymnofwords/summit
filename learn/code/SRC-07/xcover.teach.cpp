// Exact covers, teaching version.
// Input: n and m (1 <= n <= 20, 1 <= m <= 60), then m lines: the size c of a set followed by its c elements (numbers 1..n).
// Output: the number of ways to choose some of the sets so that every number 1..n lies in exactly one chosen set.
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;
int n;
std::vector<int> sets;                 // each set as a mask of n bits

// "covered" holds the elements already taken. The set that covers a column must avoid everything covered.
ll cover(int covered) {
    int full = (1 << n) - 1;
    if (covered == full) return 1;
    // Most constrained column first: count, for every uncovered column, the sets that could still cover it.
    int bestColumn = -1, bestCount = 1 << 30;
    for (int c = 0; c < n; ++c) {
        if (covered >> c & 1) continue;
        int count = 0;
        for (int s : sets) count += (s >> c & 1) && !(s & covered);
        if (count < bestCount) { bestCount = count; bestColumn = c; }
        if (count == 0) return 0;                          // a column nobody can cover: dead end
    }
    ll total = 0;
    for (int s : sets)
        if ((s >> bestColumn & 1) && !(s & covered)) total += cover(covered | s);
    return total;
}
// [endregion]

int main() {
    int m;
    std::cin >> n >> m;
    sets.assign(m, 0);
    for (int& s : sets) {
        int c;
        std::cin >> c;
        while (c--) { int x; std::cin >> x; s |= 1 << (x - 1); }
    }
    std::cout << cover(0) << "\n";
}
