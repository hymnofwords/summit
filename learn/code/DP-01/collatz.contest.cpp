// Longest halving-or-tripling chain, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int limit;
    scanf("%d", &limit);
    // [region snippet]
    vector<int> steps(limit + 1, 0);
    int bestStart = 1;
    for (int s = 2; s <= limit; ++s) {
        long long x = s;
        int taken = 0;
        while (x >= s) { x = x % 2 ? 3 * x + 1 : x / 2; ++taken; }
        steps[s] = taken + steps[x];
        if (steps[s] > steps[bestStart]) bestStart = s;
    }
    // [endregion]
    printf("%d %d\n", bestStart, steps[bestStart]);
}
