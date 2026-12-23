#include <bits/stdc++.h>
using namespace std;
// Longest chain up to N: work of the naive method (follow every chain to 1) against the table method (stop when below s).
int main() {
    printf("| limit N | start with the longest chain | its steps | steps walked, naive | steps walked, with the table | naive / table |\n|---:|---:|---:|---:|---:|---:|\n");
    for (int limit : {1000, 10000, 100000, 1000000}) {
        vector<int> steps(limit + 1, 0);
        long long naive = 0, tableWork = 0;
        int bestStart = 1;
        for (int s = 2; s <= limit; ++s) {
            long long x = s;
            int taken = 0;
            while (x >= s) { x = x % 2 ? 3 * x + 1 : x / 2; ++taken; }
            steps[s] = taken + steps[x];
            tableWork += taken;
            naive += steps[s];
            if (steps[s] > steps[bestStart]) bestStart = s;
        }
        printf("| %d | %d | %d | %lld | %lld | %.1f |\n", limit, bestStart, steps[bestStart], naive, tableWork, (double)naive / tableWork);
    }
}
