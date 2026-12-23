#include <bits/stdc++.h>
using namespace std;
int main() {
    int limit;
    scanf("%d", &limit);
    int bestStart = 1, bestSteps = 0;
    for (int s = 1; s <= limit; ++s) {
        long long x = s;
        int steps = 0;
        while (x != 1) { x = x % 2 == 0 ? x / 2 : 3 * x + 1; ++steps; }
        if (steps > bestSteps) { bestSteps = steps; bestStart = s; }
    }
    printf("%d %d\n", bestStart, bestSteps);
}
