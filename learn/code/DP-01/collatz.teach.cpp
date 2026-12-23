// Longest halving-or-tripling chain, teaching version.
// A number x follows the rule: if x is even the next number is x / 2, otherwise it is 3x + 1; the chain stops at 1.
// Input: N. Output: the starting number s in 1..N whose chain has the most steps (the smallest s if there is a tie),
// and that number of steps.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
struct Longest { int start; int steps; };

Longest longestChain(int limit) {
    vector<int> steps(limit + 1, 0);                        // steps[s] = steps from s to 1, filled in order of s
    Longest best{1, 0};
    for (int s = 2; s <= limit; ++s) {
        long long x = s;
        int taken = 0;
        while (x >= s) {                                    // walk until we fall below s: that value is already in the table
            x = x % 2 == 0 ? x / 2 : 3 * x + 1;
            ++taken;
        }
        steps[s] = taken + steps[x];
        if (steps[s] > best.steps) best = {s, steps[s]};
    }
    return best;
}
// [endregion]

int main() {
    int limit;
    cin >> limit;
    Longest b = longestChain(limit);
    cout << b.start << " " << b.steps << "\n";
}
